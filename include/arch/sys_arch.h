#ifndef SYS_ARCH_H
#define SYS_ARCH_H

#include <lwip/err.h>
#include <fiwix/sleep.h>
#include <fiwix/rand.h>

/* We make a semaphore a pointer to a resource to make valid handling easier. */
typedef struct resource *sys_sem_t;

struct mail {
	void *msg;
	struct mail *next;
};

typedef struct mailbox {
	struct mail *head;
	struct mail *tail;
	int length;
	int max_length;
 	/* The number of resources in or waiting to be in */
 	int intended_length;
 	/* Held briefly if there is an intention to add */
 	struct resource intention_lock;
	struct resource lock;
	struct resource full;
	struct resource empty;
	int valid;
} *sys_mbox_t;

typedef struct proc *sys_thread_t;

typedef int sys_prot_t; /* not actually used */
extern struct resource protect_lk;

#endif
