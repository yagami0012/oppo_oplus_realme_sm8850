// SPDX-License-Identifier: GPL-2.0-only
/* hmbird_compat.c - 兼容层里需要实体定义的部分 */
#include <linux/sched.h>
#include <linux/module.h>
#include "hmbird_compat.h"

bool global_sched_assist_enabled;
EXPORT_SYMBOL_GPL(global_sched_assist_enabled);
