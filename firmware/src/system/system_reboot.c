/*
 * system_reboot.c - restart adapter on top of the Zephyr reboot API
 */

#include <zephyr/sys/reboot.h>

#include "system_reboot.h"

void system_reboot(void)
{
	sys_reboot(SYS_REBOOT_COLD);
}
