#include <fiwix/string.h>
#include <fiwix/config.h>
#include <fiwix/sleep.h>
#include <fiwix/net/if.h>
#include <lwip/netifapi.h>

#ifdef CONFIG_NET_LWIP

/* if_name_mapping structure */
struct if_name_map if_name_mapping[IF_COUNT_MAX];
static struct resource if_name_mapping_resource = {0, 0};

static int lookup_netif_ix(struct netif *netif);

void if_name_map_init(void)
{
	extern struct netif loop_netif;
	struct if_name_map *lo_map = &if_name_mapping[0];
	strcpy(lo_map->name, "lo");
	lo_map->netif = &loop_netif;
	lo_map->valid = 1;
}

unsigned int if_create(struct netif *netif, const ip4_addr_t *ipaddr,
                       const ip4_addr_t *netmask, const ip4_addr_t *gw,
                       void *state, netif_init_fn init, netif_input_fn input)
{
	lock_resource(&if_name_mapping_resource);

	/* Find a free entry in if_name_mapping */
	int i;
	for (i = 0; i < IF_COUNT_MAX; i++) {
		if(!if_name_mapping[i].valid) {
			break;
		}
	}
	if(i >= IF_COUNT_MAX) {
		/* Run out */
		return ENOMEM;
	}

	int r = netifapi_netif_add(netif, ipaddr, netmask, gw, state, init, input);
	if(r != 0) {
		unlock_resource(&if_name_mapping_resource);
		return r;
	}

	/* If LWIP works correctly, no overflow is possible here */
	char *name = if_name_mapping[i].name;
	strncpy(name, netif->name, 2);
	int num_len = sprintk(&name[2], "%u", netif->num);
	name[num_len + 2] = '\0';

	if_name_mapping[i].netif = netif;
	if_name_mapping[i].valid = 1;

	unlock_resource(&if_name_mapping_resource);
	return 0;
}

unsigned int if_destroy(struct netif *netif)
{
	int i = lookup_netif_ix(netif);
	if(i < 0) {
		return ENOENT;
	}

	int r = netifapi_netif_remove(netif);
	if(r != 0) {
		return r;
	}

	/* No lock required here, we are basically releasing a resource */
	if_name_mapping[i].valid = 0;
	return 0;
}

/* Given a netif, find the corresponding index. Returns -1 if not found */
/* Presumes resource for if_name_mapping already held */
static int lookup_netif_ix(struct netif *netif)
{
	int i;
	for (i = 0; i < IF_COUNT_MAX; i++) {
		if(if_name_mapping[i].netif == netif && if_name_mapping[i].valid) {
			return i;
		}
	}
	return -1;
}

/* ioctl ABI functions */

#endif
