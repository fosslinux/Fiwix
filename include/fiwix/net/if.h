/*
 * fiwix/include/net/if.h
 *
 * Copyright 2025, Samuel Tyler. All rights reserved.
 * Partially taken from Linux kernel, which partially took from Berkeley UNIX,
 * authored by Ross Biro, Fred N. van Kempen.
 * Distributed under the terms of the Fiwix License.
 */

#ifdef CONFIG_NET_LWIP

#ifndef _FIWIX_NET_IF_H
#define _FIWIX_NET_IF_H

#include <fiwix/socket.h>
#include <lwip/netif.h>

struct ifmap {
	unsigned long mem_start;
	unsigned long mem_end;
	unsigned short base_addr; 
	unsigned char irq;
	unsigned char dma;
	unsigned char port;
	/* 3 bytes spare */
};

#define IFNAMSIZ 16

struct ifreq {
	char ifr_name[IFNAMSIZ]; /* Interface name */
	union {
		struct sockaddr ifr_addr;
		struct sockaddr ifr_dstaddr;
		struct sockaddr ifr_broadaddr;
		struct sockaddr ifr_netmask;
		struct sockaddr ifr_hwaddr;
		short           ifr_flags;
		int				ifr_ivalue;
		int             ifr_mtu;
		struct ifmap    ifr_map;
		char            ifr_slave[IFNAMSIZ];
		char            ifr_newname[IFNAMSIZ];
		char           *ifr_data;
	} u;
};

/*
 * This intermediate layer is primarily motivated by Linux ABI and lwIP having
 * quite different notions of an interface name. Including, length and
 * renamability.
 */

/* Linux 2.2 supported a maximum of 255 interfaces. */
/*
 * Limitation could be removed by changing to a linked list at the cost of
 * performance and complexity.
 */
#define IF_COUNT_MAX 255

struct if_name_map {
	char name[IFNAMSIZ];
	struct netif *netif;
	char valid;
};

extern struct if_name_map if_name_mapping[IF_COUNT_MAX];

void if_name_map_init(void);

/* kernel-internal */
unsigned int if_create(struct netif *, const ip4_addr_t *, const ip4_addr_t *,
                       const ip4_addr_t *, void *, netif_init_fn,
                       netif_input_fn);
unsigned int if_destroy(struct netif *);

/* ABI */

#endif

#endif
