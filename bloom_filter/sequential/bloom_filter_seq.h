#ifndef __BLOOM_H__
#define __BLOOM_H__

#include <cstdint>
#include <vector>

// protocols
#define TCP 0
#define UDP 1
#define ICMP 2

struct header_t {
    int src_port;
    int dest_port;
    int src_ip;
    int dest_ip;
    int protocol;
};

#endif
