// 用于记录DNS表的内容
#include"uthash.h"
void load_dns_table(struct DNS* dns);
struct DNS_table {
    char ip[16];//ip地址   
    char domain[256];//对应域名
    UT_hash_handle hh;//Uthash需要
};
