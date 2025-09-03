#include <lwip/err.h>
#include <fiwix/sleep.h>

/* We make a semaphore a pointer to a resource to make valid handling easier. */
typedef struct resource *sys_sem_t;
err_t sys_sem_new(sys_sem_t *, u8_t count);
void sys_sem_signal(sys_sem_t *);
u32_t sys_arch_sem_wait(sys_sem_t *, u32_t timeout);
void sys_sem_free(sys_sem_t *);
int sys_sem_valid(sys_sem_t *);
void sys_sem_set_invalid(sys_sem_t *);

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

err_t sys_mbox_new (sys_mbox_t *mbox, int size);
void sys_mbox_post (sys_mbox_t *mbox, void *msg);
err_t sys_mbox_trypost (sys_mbox_t *mbox, void *msg);
err_t sys_mbox_trypost_fromisr (sys_mbox_t *mbox, void *msg);
u32_t sys_arch_mbox_fetch (sys_mbox_t *mbox, void **msg, u32_t timeout);
u32_t sys_arch_mbox_tryfetch (sys_mbox_t *mbox, void **msg);
void sys_mbox_free (sys_mbox_t *mbox);
int sys_mbox_valid (sys_mbox_t *mbox);
void sys_mbox_set_invalid (sys_mbox_t *mbox);

void sys_msleep(u32_t ms);
typedef struct proc *sys_thread_t;
sys_thread_t sys_thread_new();
void sys_init(void);
