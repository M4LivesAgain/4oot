#!/usr/bin/env bash
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
NDK="${ANDROID_NDK_HOME:-${ANDROID_NDK_ROOT:-}}"
if [ -z "$NDK" ]; then
    echo "Set ANDROID_NDK_HOME to the Android NDK path" >&2
    exit 1
fi
case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*) HOST=windows-x86_64; SUF=.cmd ;;
    Darwin) HOST=darwin-x86_64; SUF= ;;
    *) HOST=linux-x86_64; SUF= ;;
esac
export CARGO_TARGET_AARCH64_LINUX_ANDROID_LINKER="$NDK/toolchains/llvm/prebuilt/$HOST/bin/aarch64-linux-android29-clang$SUF"
cargo build --release --target aarch64-linux-android \
    --manifest-path "$ROOT/src/root/Cargo.toml" \
    --target-dir "$ROOT/.cargo-target"
cp "$ROOT/.cargo-target/aarch64-linux-android/release/4oot-root" "$ROOT/prebuilt/4oot-root"
chmod 755 "$ROOT/prebuilt/4oot-root"
echo "Built $ROOT/prebuilt/4oot-root"
