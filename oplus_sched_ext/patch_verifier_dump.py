#!/usr/bin/env python3
"""把 BPF verifier 日志在 prog load 失败时打到 dmesg（仅调试用）"""
import sys, re
path = sys.argv[1] + "/kernel/bpf/syscall.c"
src = open(path).read()
if "BPFLOG:" in src:
    print("already patched"); raise SystemExit(0)
anchor = "\terr = bpf_check(&prog, attr, uattrs, &token);\n\tif (err < 0) {\n"
if anchor not in src:
    print("!! anchor not found", file=sys.stderr); raise SystemExit(1)
inject = anchor + (
"\t\t/* DEBUG: dump verifier log to dmesg so we can see why load fails */\n"
"\t\tif (attr->log_level && attr->log_buf && attr->log_size) {\n"
"\t\t\tu32 __n = attr->log_size > (1u << 20) ? (1u << 20) : attr->log_size;\n"
"\t\t\tchar *__lb = kvmalloc(__n + 1, GFP_KERNEL);\n"
"\t\t\tif (__lb && !copy_from_user(__lb, u64_to_user_ptr(attr->log_buf), __n)) {\n"
"\t\t\t\t__lb[__n] = 0;\n"
"\t\t\t\tpr_err(\"BPFLOG: %s\\n\", __lb);\n"
"\t\t\t}\n"
"\t\t\tkvfree(__lb);\n"
"\t\t}\n"
)
src = src.replace(anchor, inject, 1)
open(path, "w").write(src)
print("patched bpf_check error path")
