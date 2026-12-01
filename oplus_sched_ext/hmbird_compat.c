// SPDX-License-Identifier: GPL-2.0-only
/* hmbird_compat.c - 兼容层里需要实体定义的部分 */
#include <linux/sched.h>
#include <linux/module.h>
#include "hmbird_compat.h"

/*
 * 注意：不能 EXPORT_SYMBOL —— oplus_bsp_sched_assist.ko 自己也导出这个符号，
 * 内核里再导出一次会让它的 insmod 报 "exports duplicate symbol ... (owned by kernel)"，
 * 而 init 因为必需模块加载失败直接 panic（实测 2026-12-01 开不了机）。
 */
bool global_sched_assist_enabled;

/* ---- sched_assist(oplus_bsp_sched_assist.ko) 侧符号的降级桩 ---- */
unsigned int g_opt_enable;

int set_ttwu_callback(void (*entry_func)(struct task_struct *task))
{
	(void)entry_func;
	return 0;
}

void hmbird_update_ux_state_cb_init(int (*func)(struct task_struct *p, int ux_state))
{
	(void)func;
}

void locking_state_systrace_c(unsigned int cpu, struct task_struct *p)
{
	(void)cpu;
	(void)p;
}

void ux_state_systrace_c(unsigned int cpu, struct task_struct *p)
{
	(void)cpu;
	(void)p;
}
