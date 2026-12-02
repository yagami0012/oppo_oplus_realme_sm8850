/* SPDX-License-Identifier: GPL-2.0 */
/*
 * A17(6.12.69) 厂商 hmbird 模块新增的 6 个 tracepoint，6.12.58 官方源码里没有。
 * 内置编译后 vmlinux BTF 会生成 TYPEDEF btf_trace_<name> 与 __bpf_trace_<name>，
 * hmbird 用户态 libbpf 解析 SEC("tp_btf/<name>") 时才能成功；否则 -3 (ESRCH)。
 *
 * TP_PROTO 必须与 BPF 对象里 BPF_PROG(...) 的声明逐字一致，
 * 否则 verifier 报 "R2 type=scalar expected=ptr_" (-13 EACCES)。
 * TP_STRUCT__entry 的字段布局必须与设备
 * /sys/kernel/tracing/events/.../format 逐字段一致（偏移/类型）。
 */
#undef TRACE_SYSTEM
#define TRACE_SYSTEM hmbird_extra

#if !defined(_TRACE_HMBIRD_EXTRA_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_HMBIRD_EXTRA_H

#include <linux/tracepoint.h>
#include <linux/sched.h>
#include <linux/string.h>

struct rq;
struct scx_dispatch_q;

TRACE_EVENT(hmbird_dispatch_enqueue_locked,
	TP_PROTO(struct scx_dispatch_q *dsq, struct task_struct *p),
	TP_ARGS(dsq, p),
	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
	),
	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
	),
	TP_printk("hmbird_dispatch_enqueue_locked task[%s][%d]",
		  __entry->comm, __entry->pid)
);

TRACE_EVENT(hmbird_task_can_run_on_rq,
	TP_PROTO(struct task_struct *p, struct rq *rq),
	TP_ARGS(p, rq),
	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(pid_t, pid)
	),
	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
	),
	TP_printk("hmbird_task_can_run_on_rq task[%s][%d]",
		  __entry->comm, __entry->pid)
);

TRACE_EVENT(hmbird_feature_params_update,
	TP_PROTO(unsigned int param_idx, unsigned int val),
	TP_ARGS(param_idx, val),
	TP_STRUCT__entry(
		__field(unsigned int, param_idx)
		__field(unsigned int, val)
	),
	TP_fast_assign(
		__entry->param_idx = param_idx;
		__entry->val = val;
	),
	TP_printk("hmbird_feature_params_update:param_idx=%u, val=%u",
		  __entry->param_idx, __entry->val)
);

TRACE_EVENT(hmbird_uclamp_ctrl_update,
	TP_PROTO(unsigned int enable),
	TP_ARGS(enable),
	TP_STRUCT__entry(
		__field(unsigned int, val)
	),
	TP_fast_assign(
		__entry->val = enable;
	),
	TP_printk("val=%u", __entry->val)
);

TRACE_EVENT(hmbird_update_camera_sub_scene,
	TP_PROTO(u64 sub_scene_bit),
	TP_ARGS(sub_scene_bit),
	TP_STRUCT__entry(
		__field(unsigned long, sub_scene_bit)
	),
	TP_fast_assign(
		__entry->sub_scene_bit = (unsigned long)sub_scene_bit;
	),
	TP_printk("hmbird_update_camera_sub_scene : sub_scene_bit %lu",
		  __entry->sub_scene_bit)
);

TRACE_EVENT(hmbird_config_cam_task_effect,
	TP_PROTO(struct task_struct *p, unsigned int effect_type),
	TP_ARGS(p, effect_type),
	TP_STRUCT__entry(
		__array(char, comm, TASK_COMM_LEN)
		__field(int, pid)
		__field(unsigned int, effect_type)
	),
	TP_fast_assign(
		memcpy(__entry->comm, p->comm, TASK_COMM_LEN);
		__entry->pid = p->pid;
		__entry->effect_type = effect_type;
	),
	TP_printk("hmbird_config_cam_task_effect : task[%s][%d], effect_type=%d",
		  __entry->comm, __entry->pid, __entry->effect_type)
);

#endif /* _TRACE_HMBIRD_EXTRA_H */

#undef TRACE_INCLUDE_PATH
#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_PATH .
#define TRACE_INCLUDE_FILE trace_hmbird_extra
#include <trace/define_trace.h>
