#include <lwip/sys.h>
#include <fiwix/sleep.h>
#include <fiwix/mm.h>
#include <fiwix/string.h>
#include <fiwix/timer.h>

err_t sys_sem_new(sys_sem_t *sem, u8_t count)
{
	*sem = (struct resource *)kmalloc(sizeof(struct resource));
	if(!*sem) {
		return ERR_MEM;
	}
	(*sem)->locked = count;
	(*sem)->wanted = 0;
	return ERR_OK;
}

void sys_sem_signal(sys_sem_t *sem)
{
	/* Optimization: don't disable interrupts, etc if there is nothing to do. */
	if (!(*sem)->locked) {
		return;
	}
	unlock_resource(*sem);
}

u32_t sys_arch_sem_wait(sys_sem_t *sem, u32_t timeout)
{
	/* timeout is in ms, TICK is in us */
	u32_t ticks = timeout * 1000 / TICK;

	return lock_resource_timeout(*sem, ticks) ? SYS_ARCH_TIMEOUT : 0;
}

void sys_sem_free(sys_sem_t *sem)
{
	kfree((unsigned int)*sem);
}

int sys_sem_valid(sys_sem_t *sem)
{
	return *sem == NULL;
}

void sys_sem_set_invalid(sys_sem_t *sem)
{
	*sem = NULL;
}
