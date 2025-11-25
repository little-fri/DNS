#include<stdio.h>
#include<string.h>
#include <winsock2.h>  
#include <ws2tcpip.h> 
#include"setup_and_free.h"
//读取参数信息的实现
void get_parameter(int argc, char* argv[], struct parameter_info* param) {
    param->debug_level = 0;                          // 默认无调试
    strncpy(param->dst_ip, "202.106.0.20", 15);      // 默认服务器名字
    strncpy(param->table_addr, "dnsrelay.txt", 63);  // 默认DNS表路径

    for (int i = 1; i < argc; i++) {
        // 调试等级
        if (strcmp(argv[i], "-d") == 0) {
            param->debug_level = 1;
        }
        else if (strcmp(argv[i], "-dd") == 0) {
            param->debug_level = 2;
        }
        // 目标服务器ip
        else if (strchr(argv[i], '.') != NULL) {
            strncpy(param->dst_ip, argv[i], 15);
        }
        // 本地DNS路径
        else if (strchr(argv[i], '\\') != NULL) {
            strncpy(param->table_addr, argv[i], 63);
        }
    }
}
void server_start(struct DNS& dns) {
    // 初始化Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Winsock初始化失败\n");
        return;
    }
    // 创建UDP socket
    dns.sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (dns.sock == INVALID_SOCKET) {
        printf("Socket创建失败\n");
        WSACleanup();
        return;
    }
    // 绑定socket到本地端口53
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(53);
    if (bind(dns.sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Socket绑定失败\n");
        closesocket(dns.sock);
        WSACleanup();
        return;
    }
    printf("Socket创建并绑定成功\n");
}
void free_resource(struct DNS& dns) {
    // 关闭socket
    closesocket(dns.sock);
    // 清理Winsock
    WSACleanup();
    printf("资源已释放，程序退出\n");
}