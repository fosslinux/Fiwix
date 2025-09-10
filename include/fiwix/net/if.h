/*
 * fiwix/include/net/if.h
 *
 * Copyright 2025, Samuel Tyler. All rights reserved.
 * Partially taken from Linux kernel, which partially took from Berkeley UNIX,
 * authored by Ross Biro, Fred N. van Kempen.
 * Distributed under the terms of the Fiwix License.
 */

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

#endif
