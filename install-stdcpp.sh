#!/bin/sh
set -eu

include_dir="$(cd "$(dirname "$0")/tools/clang" && pwd)"
src="$include_dir/bits/stdc++.h"
dst=/usr/local/include/bits/stdc++.h

check_header() {
    printf '#include <bits/stdc++.h>\nint main() { std::vector<int> v; }\n' |
        clang++ -std=c++20 -x c++ -fsyntax-only "$@" -
}

# 先检查仓库里的头文件。只更新本脚本安装的版本，保留其他同名文件。
check_header -I"$include_dir"
if cmp -s "$src" "$dst"; then
    echo "已安装，内容一致：$dst"
elif [ -L "$dst" ] || { [ -e "$dst" ] && ! grep -qF '// Algorithm OJ compatibility header for Clang/libc++.' "$dst"; }; then
    echo "保留已有文件或符号链接，未安装：$dst" >&2
    exit 1
else
    sudo /bin/mkdir -p /usr/local/include/bits
    sudo /usr/bin/install -m 644 "$src" "$dst"
fi

trace=$(check_header -H 2>&1) || { echo "$trace" >&2; exit 1; }
if ! printf '%s\n' "$trace" | grep -Fxq ". $dst"; then
    echo "Clang 未直接使用 $dst，请检查头文件搜索路径" >&2
    exit 1
fi
echo "Clang 已确认使用 $dst"
