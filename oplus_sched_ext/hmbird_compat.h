/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * hmbird_compat.h - 让 OPPO hmbird sched_ext 源码在自编 GKI 内核树里能编译的最小兼容层。
 *
 * 背景：真正的 struct oplus_task_struct 与 sched_assist 助手（get_oplus_task_struct /
 * oplus_get_ux_state / locking_protect_enable / task_prio_type / test_task_is_fair）
 * 都在厂商模块 oplus_bsp_sched_assist.ko 里，自编内核树没有。
 * 本文件给降级桩：get_oplus_task_struct() 恒返回 NULL，UX 类 hint 一律中性值。
 * 效果：49 个 kfunc 全部可注册 -> hmbird BPF 场景能 load；代价：依赖 UX 状态的 boost 失效。
 * 后续可以把这些桩换成 LOOKUP_KERNEL_SYMBOL 运行时绑定，接回厂商模块。
 */
#ifndef _HMBIRD_COMPAT_H_
#define _HMBIRD_COMPAT_H_

#include <linux/sched.h>
#include <linux/types.h>
#include <linux/cpumask.h>
#include <linux/spinlock.h>

/* sa_common.h 里的宏 */
#define SCHED_ASSIST_UX_MASK		0x000000ff

/* 摘自 vendor sched_assist/sa_common_struct.h，布局保持一致 */
struct scx_entity {
	/* for Hmbird II scene */
	unsigned long		sched_prop;
	cpumask_t		cpus_mask_back;
	bool			need_back;
	bool			scx_user_ptr_flag;
	/* for Camera scene */
	int			stage;
	int			pipeline;
};

/* 桩恒返回 NULL，本结构不会在运行期被 deref，仅需可编译 */
struct oplus_task_struct {
	unsigned long		locking_start_time;
	struct scx_entity	scx;
};

extern bool global_sched_assist_enabled;

static inline struct oplus_task_struct *get_oplus_task_struct(struct task_struct *p)
{
	(void)p;
	return NULL;
}

static inline int oplus_get_ux_state(struct task_struct *p)
{
	(void)p;
	return 0;
}

static inline bool test_task_is_fair(struct task_struct *p)
{
	(void)p;
	return true;
}

static inline int task_prio_type(struct task_struct *p)
{
	(void)p;
	return 0;
}

static inline bool locking_protect_enable(void)
{
	return false;
}

static inline bool test_task_ux(struct task_struct *p)
{
	(void)p;
	return false;
}

static inline void hmbird_update_ux_state(struct task_struct *p, int state)
{
	(void)p;
	(void)state;
}

#endif /* _HMBIRD_COMPAT_H_ */
