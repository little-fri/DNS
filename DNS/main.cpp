#include<stdio.h>
#include"setup_and_free.h"
#include <winsock2.h>  
#include <ws2tcpip.h> 
#include"server.h"
#include"bug_print.h"
int gflag = 0;//全局退出键，0表示退出，1表示继续执行
int main(int argc, char* argv[]) {
	struct DNS dns;
	get_parameter(argc, argv, &(dns.params));//读取参数信息
	load_dns_table();//本地加载表
	server_start(dns);//启动server
	fd_set readfds;
	while (gflag != 0) {
		FD_ZERO(&readfds);
		FD_SET(dns.sock, &readfds);
		struct timeval t = { 0,10000 };
		int time = select(dns.sock + 1, &readfds, NULL, NULL, &t);
		if (time == 0) {
			timeout();//超时处理
		}
		else if (time < 0) {
			printf("select函数出错\n");
		}
		//正常情况
		else {
			//收到请求了
			if (FD_ISSET(dns.sock, &readfds)) {
				//接收信息
				int recvlen = recvfrom();
				//如果正确接收到的信息
				if (recvlen > 0)
					//服务器开始工作
					server_work();
			}
			else {
				printf("接收到的信息长度<=0");
			}
		}
	}
	free_resource(dns);
	return 0;
}