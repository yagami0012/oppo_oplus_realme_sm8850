// SPDX-License-Identifier: GPL-2.0-only
/*
 * hmbird_kfunc_extra.c
 *
 * 设备上 6.12.69 版 oplus_bsp_sched_ext.ko 比公开的 6.12.58 源码多出 7 个 kfunc，
 * 而设备的 BPF 场景对象（libhmbirdm.so 里三个 EM_BPF 对象）会调用它们。
 * 这里按 BPF 对象 BTF 里的原型补实现；语义未知的部分先给中性值，保证 hmbird 能 load。
 *
 * TODO(阶段2)：逐个对照设备 .ko 反汇编核对语义。
 */
#include <linux/bpf.h>
#include <linux/btf.h>
#include <linux/btf_ids.h>
#include <linux/sched.h>
#include <linux/cpumask.h>
#include "hmbird_kfunc.h"
#include "hmbird_common.h"

__bpf_kfunc_start_defs();

/* 原型: int (void) */
__bpf_kfunc int hb_bpf_cfg_camera_sub_scene(void)
{
	return 0;
}

/* 原型: unsigned int (void) */
__bpf_kfunc unsigned int hb_bpf_cfg_uclamp_ctrl_get(void)
{
	return 0;
}

/* 原型: u8 (struct task_struct *) */
__bpf_kfunc u8 hb_bpf_consume_wake_boost(struct task_struct *p)
{
	(void)p;
	return 0;
}

/* 原型: void (struct task_struct *) */
__bpf_kfunc void hb_bpf_disallow_run_rq(struct task_struct *p)
{
	(void)p;
}

/* 原型: unsigned int (struct task_struct *, struct cpumask *, bool) */
__bpf_kfunc unsigned int hb_bpf_get_allow_mask(struct task_struct *p,
					       struct cpumask *mask, bool flag)
{
	(void)flag;
	if (!p || !mask)
		return 0;
	cpumask_copy(mask, p->cpus_ptr);
	return 0;
}

/* 原型: unsigned int (unsigned int) */
__bpf_kfunc unsigned int hb_bpf_get_hmbird_feature_param(unsigned int idx)
{
	(void)idx;
	return 0;
}

/* 原型: void (struct task_struct *, u64, u64) */
__bpf_kfunc void hb_bpf_sched_prop_update_masked(struct task_struct *p,
						 u64 mask, u64 val)
{
	(void)p;
	(void)mask;
	(void)val;
}

__bpf_kfunc_end_defs();

BTF_KFUNCS_START(hmbird_kfunc_ids_extra)
BTF_ID_FLAGS(func, hb_bpf_cfg_camera_sub_scene);
BTF_ID_FLAGS(func, hb_bpf_cfg_uclamp_ctrl_get);
BTF_ID_FLAGS(func, hb_bpf_consume_wake_boost);
BTF_ID_FLAGS(func, hb_bpf_disallow_run_rq);
BTF_ID_FLAGS(func, hb_bpf_get_allow_mask);
BTF_ID_FLAGS(func, hb_bpf_get_hmbird_feature_param);
BTF_ID_FLAGS(func, hb_bpf_sched_prop_update_masked);
BTF_KFUNCS_END(hmbird_kfunc_ids_extra)

static const struct btf_kfunc_id_set hmbird_kfunc_set_extra = {
	.owner = THIS_MODULE,
	.set = &hmbird_kfunc_ids_extra,
};

int hmbird_kfunc_register_extra(void)
{
	int ret;

	ret = register_btf_kfunc_id_set(BPF_PROG_TYPE_STRUCT_OPS, &hmbird_kfunc_set_extra);
	if (ret)
		pr_err("hmbird: register extra kfunc set (struct_ops) fail: %d\n", ret);
	ret = register_btf_kfunc_id_set(BPF_PROG_TYPE_TRACING, &hmbird_kfunc_set_extra);
	if (ret)
		pr_err("hmbird: register extra kfunc set (tracing) fail: %d\n", ret);
	return ret;
}
