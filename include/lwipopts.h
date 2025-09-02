/* Use the existing allocator. */
#define MEM_CUSTOM_ALLOCATOR 1
#define MEM_CUSTOM_FREE kfree
#define MEM_CUSTOM_MALLOC kmalloc
#define MEM_CUSTOM_CALLOC kcalloc

/* Enable parts of lwIP */
#define LWIP_ARP 1
#define LWIP_ETHERNET 1
#define LWIP_IPV4 1
#define IP_FORWARD 1
#define LWIP_ICMP 1
#define LWIP_DHCP 1
#define LWIP_DNS 1
#define LWIP_UDP 1
#define LWIP_TCP 1
#define LWIP_NETIF_API 1
#define LWIP_SOCKET 1
#define LWIP_IPV6 1
#define LWIP_IPV6_DHCP6 1

/* have a loopback interface */
/*
 * At some point, this should be removed or interfaced with the kernel
 * network API.
 */
#define LWIP_NETIF_LOOPBACK 1


/* Fiwix does not provide a mutex datastructure. */
#define LWIP_COMPAT_MUTEX 1
