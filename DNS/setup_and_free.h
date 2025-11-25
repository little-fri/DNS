#include"table.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>  
#include <ws2tcpip.h> 
void get_parameter(int argc, char* argv[], struct parameter_info* param);
void server_start(struct DNS* dns);
void free_resource(struct DNS* dns);
struct parameter_info {
	int debug_level;//调试等级
	char dst_ip[16];//目标服务器IP
	char table_addr[64];//本地DNS表地址
}parameter_info;

struct DNS {
	int sock;//socket
	char dns_table_path[64];//本地DNS表路径
	char upstream_dns_ip[16];//上游DNS服务器IP
	struct parameter_info params;//参数信息
	DNS_table *table;//存放uthash后的本地dns表
}DNS; 
