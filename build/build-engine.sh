#!/usr/bin/env bash
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
NDK="${ANDROID_NDK_HOME:-${ANDROID_NDK_ROOT:-}}"
if [ -z "$NDK" ]; then
    echo "Set ANDROID_NDK_HOME to the Android NDK path" >&2
    exit 1
fi
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) HOST=windows-x86_64 ;;
    Darwin) HOST=darwin-x86_64 ;;
    *) HOST=linux-x86_64 ;;
esac
BIN="$NDK/toolchains/llvm/prebuilt/$HOST/bin"
CXX="$BIN/aarch64-linux-android29-clang++"
[ -x "$CXX" ] || CXX="$CXX.cmd"
"$CXX" -std=c++20 -O2 -DOOT4_LIVE_KERNEL_EXPLOIT -fPIE -pie -static \
    -o "$ROOT/prebuilt/4oot" "$ROOT/src/engine/4oot_engine.cpp"
if [ -x "$BIN/llvm-strip" ]; then
    "$BIN/llvm-strip" -s "$ROOT/prebuilt/4oot"
elif [ -x "$BIN/llvm-strip.exe" ]; then
    "$BIN/llvm-strip.exe" -s "$ROOT/prebuilt/4oot"
fi
chmod 755 "$ROOT/prebuilt/4oot"
echo "Built $ROOT/prebuilt/4oot"
