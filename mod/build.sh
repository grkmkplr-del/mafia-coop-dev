#!/bin/sh
# Builds coop_probe.asi without the Windows SDK (clang/lld 18).
set -e
cd "$(dirname "$0")"
for l in kernel32 user32 ws2_32 gdi32; do llvm-dlltool -m i386 -k -d $l.def -l $l.lib; done
clang --target=i686-pc-windows-msvc -I. -O2 -ffreestanding -fno-builtin -fno-stack-protector -mno-sse -Wall -c probe.c -o probe.obj
lld-link /dll /entry:DllMain /nodefaultlib /machine:x86 /safeseh:no /out:coop_probe.asi probe.obj kernel32.lib user32.lib ws2_32.lib gdi32.lib
sha256sum coop_probe.asi
