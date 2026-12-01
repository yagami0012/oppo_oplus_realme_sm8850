# oplus_sched_ext (D1 实验)

把 OPPO 风驰（hmbird）的 sched_ext 模块源码编进**我们自己的内核树**，目的只有一个：
让模块 BTF 与 vmlinux BTF 同源生成。厂商预编译的 `oplus_bsp_sched_ext.ko` 的 BTF 是对
**原厂** vmlinux BTF 的 split BTF，自编内核上注册不了 → 49 个 `hb_bpf_*` kfunc 解析不到
→ `BPF_PROG_LOAD` 返回 -22，`/proc/oplus_hmbird/scene_stat` 永远停在 `0 (init)`。

## 内容
- 源码：OnePlusOSS `android_kernel_modules_and_devicetree_oneplus_mt6993`
  分支 `oneplus/mt6993_b_16.0_ace_6_ultra` 的 `vendor/oplus/kernel/cpu/sched_ext/`（6.12.58）
- `hmbird_compat.[ch]`：sched_assist 依赖的降级桩（UX hint 恒中性）
- `hmbird_kfunc_extra.c`：设备 6.12.69 模块比公开源码多出的 7 个 kfunc（语义待核对）
- `install_into_kernel.sh <kernel_src>`：挂进 `kernel/sched/oplus_sched_ext/` 并开 config

## 用法（CI 里）
```
bash ./<repo>/oplus_sched_ext/install_into_kernel.sh ./common
```
产物：`common/kernel/sched/oplus_sched_ext/oplus_sched_ext.ko`

## 验收（刷机后）
```
su 0 ls /sys/kernel/btf/ | grep oplus_sched_ext      # 模块 BTF 已注册
grep -c hb_bpf_ /proc/kallsyms                        # 49+ 个 kfunc 在
cat /proc/oplus_hmbird/scene_stat                     # load_ret 应为 1，bpf_status 前进到 2
```
