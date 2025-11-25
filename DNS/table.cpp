#include"table.h"
#include<stdio.h>
#include"uthash.h"
#include"setup_and_free.h"
void load_dns_table(struct DNS* dns) {
	FILE* fp;
    char line[200];
    char ip[16];
    char domain[64];
	fp = fopen(dns->dns_table_path,"r");
	if (!fp) {
		printf("本地table文件打开失败\n");
		return;
	}
    (dns->table) = NULL;
    while (fgets(line, sizeof(line), fp)) {
        DNS_table* line_hash;
        // 获得一对ip和域名
        sscanf(line, "%s %s", ip, domain);
        line_hash = (DNS_table*)malloc(sizeof(DNS_table));
        // 转换到uthash表中
        strcpy(line_hash->ip, ip);
        strcpy(line_hash->domain, domain);
        // 加入哈希表
        HASH_ADD_STR(dns->table, domain, line_hash);
    }
    fclose(fp);

}
void free_table(struct DNS* dns) {
    DNS_table* current, * tmp;
    HASH_ITER(hh, dns->table, current, tmp) {
        HASH_DEL(dns->table, current);
        free(current);
    }
}