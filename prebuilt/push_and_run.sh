#!/usr/bin/env bash
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"
ADB=(adb)
if [ -n "$1" ]; then ADB+=(-s "$1"); fi

"${ADB[@]}" shell "mkdir -p /data/local/tmp/.4oot"
"${ADB[@]}" push "$HERE/4oot" /data/local/tmp/4oot
for f in 4oot-root ksud kernelsu-quest.ko SukiSU_Nova.apk susfs_module.zip tmsvc; do
    "${ADB[@]}" push "$HERE/$f" "/data/local/tmp/.4oot/$f"
done
"${ADB[@]}" shell "chmod 755 /data/local/tmp/4oot /data/local/tmp/.4oot/4oot-root /data/local/tmp/.4oot/ksud /data/local/tmp/.4oot/tmsvc; chmod 644 /data/local/tmp/.4oot/kernelsu-quest.ko /data/local/tmp/.4oot/SukiSU_Nova.apk /data/local/tmp/.4oot/susfs_module.zip"
"${ADB[@]}" shell "cd /data/local/tmp && pkill -9 -x 4oot 2>/dev/null; rm -f 4oot.log; nohup ./4oot > 4oot.log 2>&1 &"
echo "4oot started. Follow the log with: adb shell tail -f /data/local/tmp/4oot.log"
