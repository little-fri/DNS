#include"get_and_analysis_DNS.h"
// 解析DNS响应报文中的域名和IP地址
int anaylys_dns_response(const uint8_t* data, int data_len, char* domain, char* ip_str, int ip_maxlen) {
    DNSHeader* header = (DNSHeader*)data;
    int offset = 12;
    // 解析响应中的域名
    int qname_len = parse_dns_name(data, offset, domain, 256);
    if (qname_len < 0) return -1;
    offset += qname_len + sizeof(DNSQuestion);
    // 检查回答数
    int ancount = ntohs(header->ancount);
    if (ancount == 0) return -1;
    // 解析第一条回答记录
    for (int i = 0; i < ancount; i++) {
        int ans_name_len = parse_dns_name(data, offset, NULL, 0);
        if (ans_name_len < 0) return -1;
        offset += ans_name_len;
        // 读取类型和类
        uint16_t type = ntohs(*(uint16_t*)(data + offset));
        offset += 2;
        uint16_t qclass = ntohs(*(uint16_t*)(data + offset));
        offset += 2;
        // 只处理IPv4
        if (type != 1 || qclass != 1) {
            offset += 4 + 2 + ntohs(*(uint16_t*)(data + offset + 4)); // 跳过TTL+数据长度+数据
            continue;
        }
        // 跳过TTL（4字节）和数据长度（2字节）
        offset += 4;
        uint16_t data_len_field = ntohs(*(uint16_t*)(data + offset));
        offset += 2;
        // 提取IPv4地址
        if (data_len_field == 4 && (offset + 4) <= data_len) {
            snprintf(ip_str, ip_maxlen, "%d.%d.%d.%d",
                data[offset], data[offset + 1], data[offset + 2], data[offset + 3]);
            return 0;
        }
        break;
    }
    return 0;
}
// 解析DNS查询包中的域名
int parse_dns_name(const uint8_t* data, int offset, char* domain, int maxlen) {
    int i = offset, j = 0;
    uint8_t len;
    int jumped = 0;         // 标记是否遇到压缩指针
    int i_origin;    // 保存主路径偏移

    while ((len = data[i]) != 0) {
        // 检查是否是压缩指针（最高两位为11）
        if ((len & 0xC0) == 0xC0) {
            if (!jumped) {
                i_origin = i;  // 记录此时的i
                jumped = 1;
            }
            // 提取压缩指针偏移量（两个字节）
            i = ((len & 0x3F) << 8) | data[i + 1];
        }
        else {
            i++;  // 跳过长度字节
            // 每个 label 前加 '.'（除了第一个）
            if (j > 0) domain[j++] = '.';
            if (j + len >= maxlen - 1) return -1;
            memcpy(domain + j, data + i, len);
            i += len;  j += len;
        }
    }
    domain[j] = '\0';
    return jumped ? i_origin + 2 - offset : i + 1 - offset;
}