#include "uthash.h"
#include"get_and_analysis_DNS.h"
#include <time.h>
#include <winsock2.h>
#define RELAY_TIMEOUT 1            // ≥¨ ± ±º‰£®√Î£©

void forward_query_to_upstream(struct DNS* ctx, const uint8_t* query_buffer, int query_len, int question_section_len,
    struct sockaddr_in client_addr);
void recv_query(struct DNS* ctx, struct sockaddr_in client_addr, uint8_t* query_buffer, int query_len);
void print_debug(const char* format, ...);
int isDnsResponse(unsigned short flags);
int parse_dns_name(const uint8_t* data, int offset, char* domain, int maxlen);