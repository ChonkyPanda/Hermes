#ifndef HERMES_ETHERNET_H
#define HERMES_ETHERNET_H

#include <linux/if_ether.h>
#include <stdint.h>

struct eth_hdr {
    unsigned char dmac[6];
    unsigned char smac[6];
    uint16_t ethertype;
    unsigned char payload[];
} __attribute__((packed));

#endif
