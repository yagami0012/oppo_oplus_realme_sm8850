# SPDX-License-Identifier: GPL-2.0-only
obj-$(CONFIG_OPLUS_HMBIRD_SCHED_EXT) += oplus_sched_ext.o

oplus_sched_ext-y := main.o hmbird_compat.o hmbird_extra_tp.o hmbird_kfunc.o hmbird_kfunc_extra.o \
	hmbird_common_sysctl.o hmbird_dfx.o hmbird_minidump.o \
	hmbird_II/hmbird_II.o hmbird_II/hmbird_II_freqgov.o \
	hmbird_II/hmbird_II_shadow_tick.o hmbird_II/hmbird_II_sysctl.o \
	hmbird_II/hmbird_II_critical_task_monitor.o \
	hmbird_CameraScene/hmbird_CameraScene.o hmbird_CameraScene/hmbird_CameraBoost.o \
	hmbird_CameraScene/hmbird_CameraScene_sysctl.o

ccflags-y += -I$(srctree)/kernel/sched -Wno-unused-function
