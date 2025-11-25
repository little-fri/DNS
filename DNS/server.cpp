#include "server.h"

void timeout() {

}

void recv_query(struct DNS* ptr, struct sockaddr_in client_addr, uint8_t* query_buffer, int query_len) {
    char domain[256];
    uint8_t response_buffer[MAX_DNS_PACKET_SIZE];
    if (query_len < DNS_HEADER_SIZE) {
        print_debug("接收数据包长度过小：%d 字节\n", query_len);
        return;
    }
    DNSHeader* header = (DNSHeader*)query_buffer;
    if (ntohs(header->qdcount) != 1) {
        print_debug("接收问题数不为1: %d\n", ntohs(header->qdcount));
        return;
    }
    // 如果是上游服务器发给我的响应包
    if (isDnsResponse(header->flags)) {
        char response_domain[256] = { 0 };
        char ip_str[16] = { 0 };
        // 解析上游响应中的域名和IP
        if (anaylys_dns_response(query_buffer, query_len, response_domain, ip_str, sizeof(ip_str)) == 0) {
            print_debug("上游DNS响应：%s -> %s\n", response_domain, ip_str);
            // 将上游响应直接转发给待响应的客户端
            sendto(ptr->sock, (char*)query_buffer, query_len, 0,(struct sockaddr*)&client_addr, sizeof(client_addr));
            print_debug("已转发上游响应给客户端\n");
        }
        else {
            print_debug("解析上游响应失败\n");
        }
        return;
    }
	// 如果是客户端发来的查询包
    int qname_len = parse_dns_name(query_buffer, DNS_HEADER_SIZE, domain, sizeof(domain));
    if (qname_len < 0) {
        print_debug("解析域名失败\n");
        return;
    }
    print_debug(domain);
    DNSQuestion* question = (DNSQuestion*)(query_buffer + DNS_HEADER_SIZE + qname_len);
    uint16_t qtype = ntohs(question->qtype);
    uint16_t qclass = ntohs(question->qclass);
    int question_section_len = qname_len + sizeof(DNSQuestion);
    if (qtype == 1 && qclass == 1) {
        print_debug("收到IPV4查询: %s\n", domain);
    }
    else {
        print_debug("收到非IPV4查询: %s\n", domain);
        return;
    }
	// 查询本地DNS表
    DNS_table* record;
    HASH_FIND_STR(ptr->table, domain, record);
    if (record) {
        if (strcmp(record->ip, "0.0.0.0") == 0) {
            print_debug("域名被拦截 %s\n", domain);
            int send_len =
                build_dns_error_response(response_buffer, query_buffer, question_section_len, 3);
            sendto(ptr->sock, (char*)response_buffer, send_len, 0, (struct sockaddr*)&client_addr,
                sizeof(client_addr));
            return;
        }
        print_debug("找到记录 %s -> %s\n", domain, record->ip);
        int send_len = build_standard_dns_response(response_buffer, query_buffer, question_section_len, record->ip);
        sendto(ptr->sock, (char*)response_buffer, send_len, 0, (struct sockaddr*)&client_addr,
            sizeof(client_addr));
        return;
    }

    //输出转发信息
    //查询转发到上游DNS服务器
    forward_query_to_upstream(ptr, query_buffer, query_len, question_section_len, client_addr);
}
void print_debug(const char* format, ...) {
    if (11111111 != 2) return;//调试模式

    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
}
//----------------------------------------------------------------------------------------
// 判断DNS报文是否为响应报文
int isDnsResponse(unsigned short flags) {
    // 检查标志字段的最高位（QR位），1表示响应，0表示查询[7,8](@ref)
    return (flags & 0x8000) ? 1 : 0; // 0x8000 对应二进制 10000000 00000000
}
