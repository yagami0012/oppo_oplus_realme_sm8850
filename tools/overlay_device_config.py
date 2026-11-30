#!/usr/bin/env python3
import re
import sys
from pathlib import Path


PROTECT_RE = re.compile(
    r"^CONFIG_(KSU|KSU_.*|REKERNEL.*|BBG.*|MQ_IOSCHED.*|IP_SET.*|IP6_NF.*|TCP_CONG.*|NETFILTER.*|TMPFS.*|ZRAM.*|CRYPTO_LZ4.*|LZ4.*|ADIOS.*|STATIC_USERMODEHELPER|BT_HCIVHCI|NTSYNC|NAMESPACES|PID_NS|IPC_NS|USER_NS|SYSVIPC|DEVTMPFS|POSIX_MQUEUE|CC_OPTIMIZE_FOR_PERFORMANCE|HEADERS_INSTALL|RUST|ANDROID_BINDER_IPC_RUST|LOCALVERSION|LOCALVERSION_AUTO)$"
)
ABI_RE = re.compile(r"TASK_STRUCT|MODVERSIONS|KALLSYMS|ARM64_|PAGES|VA_BITS|LTO|CFI")


def parse_entry(line):
    text = line.strip()
    if not text.startswith("CONFIG_") or text.startswith("#"):
        return None
    if "=" not in text:
        return None
    key, value = text.split("=", 1)
    if not key:
        return None
    return key, value


def main():
    if len(sys.argv) != 4:
        print("用法: overlay_device_config.py OUR_CONFIG DEVICE_CONFIG OUT_CONFIG", file=sys.stderr)
        return 2

    our_config = Path(sys.argv[1])
    device_config = Path(sys.argv[2])
    out_config = Path(sys.argv[3])

    our_lines = our_config.read_text(encoding="utf-8", errors="replace").splitlines(keepends=True)
    our_entries = {}
    for index, line in enumerate(our_lines):
        entry = parse_entry(line)
        if entry is None:
            continue
        key, value = entry
        our_entries.setdefault(key, []).append((index, value))

    device_entries = {}
    for line in device_config.read_text(encoding="utf-8", errors="replace").splitlines():
        entry = parse_entry(line)
        if entry is None:
            continue
        key, value = entry
        if PROTECT_RE.match(key):
            continue
        if key not in device_entries:
            device_entries[key] = value

    out_lines = list(our_lines)
    replaced = 0
    appended = 0
    added_header = False
    abi_changes = []

    for key, device_value in device_entries.items():
        matches = our_entries.get(key)
        if matches:
            old_values = []
            changed = False
            for index, old_value in matches:
                old_values.append(old_value)
                if old_value != device_value:
                    out_lines[index] = f"{key}={device_value}\n"
                    changed = True
            if changed:
                replaced += 1
                unique_old = " / ".join(dict.fromkeys(old_values))
                if ABI_RE.search(key):
                    abi_changes.append(f"{key}: {unique_old} -> {device_value}")
        else:
            if not added_header:
                out_lines.append("# --- 以下为用户设备配置对齐项 ---\n")
                added_header = True
            out_lines.append(f"{key}={device_value}\n")
            appended += 1
            if ABI_RE.search(key):
                abi_changes.append(f"{key}: (新增) {device_value}")

    out_config.write_text("".join(out_lines), encoding="utf-8")

    print(f"替换数: {replaced}")
    print(f"追加数: {appended}")
    print("ABI 相关改动:")
    if abi_changes:
        for item in abi_changes:
            print(f"  {item}")
    else:
        print("  (无)")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
