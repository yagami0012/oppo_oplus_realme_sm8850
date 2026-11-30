#!/usr/bin/env bash
set -u

if [[ $# -lt 1 ]]; then
  echo "用法: $0 <.config>" >&2
  exit 2
fi

config_file=$1
if [[ ! -f "$config_file" ]]; then
  echo "配置文件不存在: $config_file" >&2
  exit 1
fi

get_value() {
  local key=$1
  awk -F= -v key="$key" '$1 == key {print substr($0, length(key) + 2); exit}' "$config_file"
}

failed=0
check_value() {
  local key=$1
  local expected=$2
  local actual
  actual="$(get_value "$key")"
  if [[ -z "$actual" ]]; then
    echo "[FAIL] $key 未找到（期望 $expected）" >&2
    failed=1
  elif [[ "$actual" != "$expected" ]]; then
    echo "[FAIL] $key=$actual（期望 $expected）" >&2
    failed=1
  else
    echo "[PASS] $key=$actual"
  fi
}

check_value CONFIG_GKI_TASK_STRUCT_VENDOR_SIZE_MAX 1024
check_value CONFIG_KSU y
check_value CONFIG_MODVERSIONS y
check_value CONFIG_ARM64_4K_PAGES y

trim_value="$(get_value CONFIG_TRIM_UNUSED_KSYMS)"
if [[ -z "$trim_value" ]]; then
  trim_value="(未设置)"
fi
echo "CONFIG_TRIM_UNUSED_KSYMS=$trim_value（仅打印，不强制）"

if [[ "$failed" -ne 0 ]]; then
  echo "断言失败，请检查上述实际值。" >&2
  exit 1
fi

echo "所有强制断言通过。"
