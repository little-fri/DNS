#include"setup_and_free.h"
// DNS报文固定头部长度为12字节
#define DNS_HEADER_SIZE 12
// 标准DNS端口
#define DNS_PORT 53
// 最大域名长度
#define MAX_DOMAIN_LENGTH 256
// 最大UDP报文长度
#define MAX_DNS_PACKET_SIZE 512
// ID映射表结构定义
typedef struct relay_entry {
    uint16_t upstream_id;            // 转发到上游的新ID
    uint16_t client_id;              // 客户端原始ID
    struct sockaddr_in client_addr;  // 客户端地址
    uint8_t query[512];              // 查询数据缓冲区
    int question_len;                // 查询数据长度
    struct timeval timestamp;        // 时间戳，用于超时处理
    UT_hash_handle hh;               // uthash处理句柄
} RelayEntry;

typedef struct {
    // 域名部分需单独处理
    uint16_t qtype;   // 查询类型111
    uint16_t qclass;  // 查询类111
} DNSQuestion;//这个也不改

typedef struct {
    uint16_t id;       // 会话标识
    uint16_t flags;    // 各种标志位      1表示响应，0表示查询
    uint16_t qdcount;  // 问题数
    uint16_t ancount;  // 回答数
    uint16_t nscount;  // 授权记录数
    uint16_t arcount;  // 附加记录数
} DNSHeader;//固定格式，不能改

// DNS资源记录结构体
typedef struct dns_rr {
    uint16_t type;      // 记录类型
    uint16_t class_a;     // 记录类
    uint32_t ttl;       // 生存时间
    uint16_t rdlength;  // 资源数据长度
} DNS_RR;

int anaylys_dns_response(const uint8_t* data, int data_len, char* domain, char* ip_str, int ip_maxlen);