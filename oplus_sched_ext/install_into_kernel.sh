#!/bin/bash
# install_into_kernel.sh <kernel_src_root>
# 把 oplus_sched_ext 源码挂进内核树的 kernel/sched/ 下，并打开 config。
set -e
KDIR="${1:-./common}"
HERE="$(cd "$(dirname "$0")" && pwd)"

[ -d "$KDIR/kernel/sched" ] || { echo "!! $KDIR/kernel/sched 不存在"; exit 1; }

rm -rf "$KDIR/kernel/sched/oplus_sched_ext"
cp -a "$HERE" "$KDIR/kernel/sched/oplus_sched_ext"
rm -f "$KDIR/kernel/sched/oplus_sched_ext/install_into_kernel.sh"

grep -q "oplus_sched_ext" "$KDIR/kernel/sched/Makefile" || \
  echo 'obj-$(CONFIG_OPLUS_HMBIRD_SCHED_EXT) += oplus_sched_ext/' >> "$KDIR/kernel/sched/Makefile"

# 内核树里没有 kernel/sched/Kconfig，必须挂到 init/Kconfig（被顶层 Kconfig source）
grep -q "oplus_sched_ext/Kconfig" "$KDIR/init/Kconfig" || \
  echo 'source "kernel/sched/oplus_sched_ext/Kconfig"' >> "$KDIR/init/Kconfig"

CFG="$KDIR/arch/arm64/configs/gki_defconfig"
grep -q "CONFIG_OPLUS_HMBIRD_SCHED_EXT" "$CFG" || echo "CONFIG_OPLUS_HMBIRD_SCHED_EXT=y" >> "$CFG"
# 关掉模块 BTF 注册：厂商 .ko 的 split BTF 引用的是原厂 vmlinux type id，
# 和我们自编内核的 BTF 不一致 → libbpf 解析 struct_ops 成员类型时报 -22。
grep -q "DEBUG_INFO_BTF_MODULES" "$CFG" || echo "# CONFIG_DEBUG_INFO_BTF_MODULES is not set" >> "$CFG"
# 加大内核日志缓冲（8MB），让开机日志能活到 adb 连上来
grep -q "CONFIG_LOG_BUF_SHIFT" "$CFG" || echo "CONFIG_LOG_BUF_SHIFT=23" >> "$CFG"

python3 "$KDIR/kernel/sched/oplus_sched_ext/patch_verifier_dump.py" "$KDIR" || echo "!! verifier dump patch failed"

echo "== oplus_sched_ext 已挂入 $KDIR"
grep -n "oplus_sched_ext" "$KDIR/kernel/sched/Makefile" "$KDIR/init/Kconfig" || true
grep -n "OPLUS_HMBIRD_SCHED_EXT\|LOG_BUF_SHIFT" "$CFG" || true
