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
