#!/usr/bin/env python3
"""强制 verifier 打开 verbose，并把每条日志打到 dmesg（调试用）"""
import sys
kd = sys.argv[1]
# 1) verifier.c: 强制 log level = 1
p = kd + "/kernel/bpf/verifier.c"
s = open(p).read()
old = "ret = bpf_vlog_init(&env->log, attr->log_level,"
if "BPFLOG_FORCE" not in s:
    new = "ret = bpf_vlog_init(&env->log, attr->log_level ? attr->log_level : 1, /* BPFLOG_FORCE */"
    if old not in s:
        print("!! verifier anchor missing", file=sys.stderr); sys.exit(1)
    s = s.replace(old, new, 1)
    open(p, "w").write(s)
    print("patched verifier.c")
# 2) log.c: 每条 verbose 输出打到 dmesg
p = kd + "/kernel/bpf/log.c"
s = open(p).read()
if "BPFLOG:" not in s:
    old = "\tn = vscnprintf(log->kbuf, BPF_VERIFIER_TMP_LOG_SIZE, fmt, args);"
    if old not in s:
        print("!! log anchor missing", file=sys.stderr); sys.exit(1)
    s = s.replace(old, old + "\n\tpr_err(\"BPFLOG: %s\", log->kbuf);", 1)
    open(p, "w").write(s)
    print("patched log.c")
