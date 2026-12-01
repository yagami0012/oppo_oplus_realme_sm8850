#!/usr/bin/env python3
"""让模块 BTF 不再注册（厂商 .ko 的 split BTF 与自编 vmlinux BTF 编号不一致，
libbpf 解析 struct_ops 成员类型时会撞到脏类型并返回 -22）。
做法：btf_parse_module() 直接返回错误 —— 因为内核开了 CONFIG_MODULE_ALLOW_BTF_MISMATCH，
解析失败只会打一条 warning，模块照常加载。"""
import sys
kd = sys.argv[1]
p = kd + "/kernel/bpf/btf.c"
s = open(p).read()
if "SKIP_MODULE_BTF" in s:
    print("already patched"); sys.exit(0)
anchor = """static struct btf *btf_parse_module(const char *module_name, const void *data,
				    unsigned int data_size, void *base_data,
				    unsigned int base_data_size)
{
"""
if anchor not in s:
    print("!! anchor missing", file=sys.stderr); sys.exit(1)
s = s.replace(anchor, anchor + "\t/* SKIP_MODULE_BTF: 不注册模块 BTF，避免 split BTF 编号与自编 vmlinux 不一致 */\n\treturn ERR_PTR(-EINVAL);\n", 1)
open(p, "w").write(s)
print("patched btf_parse_module -> -EINVAL")
