# 4oot — Meta Quest 3 / 3S (Android 14, kernel 5.10) local root exploit

`4oot` is a recreated local privilege escalation for Meta Quest 3 / 3S headsets (Android 14, kernel 5.10). It exploits a TCPv6 socket use-after-free style primitive in the 5.10 GKI kernel to get a constrained 32-bit kernel write, turns that into full `struct cred` control over a helper process, escapes the adb cgroup, joins the init mount namespace, and loads a KernelSU module (`kernelsu-quest.ko`) so that `/system/bin/su` works.

It was tested on a Meta Quest 3S with the `panther` profile. A successful run gives `uid=0(root)` through `/system/bin/su` with full capabilities, and SELinux goes back to `Enforcing` when the stage ends.

> **Warning.** This is a kernel exploit. Use it only on hardware you own and accept that a crash, data loss, or a boot loop is possible. Root is not persistent: a reboot removes the module and returns the headset to normal. There is no warranty.

---

## Quick start (run the exploit)

1. Go to the **Releases** page of this repository and download `4oot-prebuilt.zip` (tag `v1.0`).
2. Connect the headset with USB debugging enabled and check that `adb devices` lists it.
3. Unzip and run:

```bash
adb devices
unzip 4oot-prebuilt.zip
cd 4oot-prebuilt
bash push_and_run.sh
adb shell "tail -f /data/local/tmp/4oot.log"
adb shell "su -c id"
adb shell "su -c getenforce"
```

Windows users can run the same `push_and_run.sh` from Git Bash, or use the manual `adb push` commands in [Usage](#usage).

## Quick build

```bash
export ANDROID_NDK_HOME=/path/to/android-ndk-r28c
rustup target add aarch64-linux-android
bash build/build-engine.sh
bash build/build-root.sh
```

Both scripts write their binary to `prebuilt/` (`prebuilt/4oot` and `prebuilt/4oot-root`).

---

## Repository layout

```
4oot/
├── README.md
├── LICENSE
├── .gitignore
├── build/
│   ├── build-engine.sh        builds prebuilt/4oot from src/engine
│   └── build-root.sh          builds prebuilt/4oot-root from src/root
├── src/
│   ├── engine/
│   │   ├── 4oot_engine.cpp    C++ exploit engine (runs as uid 2000 over adb)
│   │   └── oracle_sites.inc   kernel text offsets used by the KASLR oracle
│   └── root/
│       ├── Cargo.toml
│       ├── Cargo.lock
│       ├── lib.rs             Rust root stage (replaces libtiramisu-root.so)
│       └── bin/4oot-root.rs   thin main() wrapper
└── prebuilt/
    ├── push_and_run.sh        in git: pushes everything, chmods, starts 4oot in the background
    └── (binaries)             4oot, 4oot-root, ksud, kernelsu-quest.ko, SukiSU_Nova.apk,
                               susfs_module.zip, tmsvc: attached to the Releases page, not stored in git
```

The large binaries are not committed to git. Download `4oot-prebuilt.zip` from the Releases page and unzip it into `prebuilt/` (or run the build scripts, which write `4oot` and `4oot-root` there).

All source files in this folder contain no comments. Note: running `cargo build` may re-add Cargo's two automatic header lines to `src/root/Cargo.lock`; they are not comments written by this project.

---

## Requirements

- Android NDK r28c (or newer) with the `aarch64-linux-android29` clang toolchain.
- Rust toolchain with the `aarch64-linux-android` target (`rustup target add aarch64-linux-android`).
- `adb` and a Quest 3 / 3S with USB debugging enabled.

The engine is linked with `-static`, not `-static-pie`. The NDK r28 `-static-pie` hello world crashes with SIGSEGV on this device, while a plain static `ET_EXEC` works.

## Build

```bash
export ANDROID_NDK_HOME=/path/to/android-ndk-r28c
bash build/build-engine.sh
bash build/build-root.sh
```

`build-engine.sh` writes `prebuilt/4oot`. `build-root.sh` writes `prebuilt/4oot-root`.

## Releases

Prebuilt binaries are attached to the GitHub Releases page under tag `v1.0`:

- `4oot-prebuilt.zip` — full bundle with all files below and `SHA256SUMS.txt`
- `4oot` — static aarch64 exploit engine
- `4oot-root` — aarch64 PIE root stage
- `ksud` — KernelSU CLI
- `kernelsu-quest.ko` — KernelSU LKM (Quest 3 / 5.10)
- `SukiSU_Nova.apk` — KernelSU manager app
- `push_and_run.sh` — push-and-run script

After unzipping `4oot-prebuilt.zip`, run `bash push_and_run.sh` from the unzipped `4oot-prebuilt` folder.

## Usage

Fast path:

```bash
cd prebuilt
bash push_and_run.sh            # or: bash push_and_run.sh <adb-serial>
adb shell "tail -f /data/local/tmp/4oot.log"
```

Manual path:

```bash
adb shell "mkdir -p /data/local/tmp/.4oot"
adb push prebuilt/4oot               /data/local/tmp/4oot
adb push prebuilt/4oot-root           /data/local/tmp/.4oot/4oot-root
adb push prebuilt/ksud                /data/local/tmp/.4oot/ksud
adb push prebuilt/kernelsu-quest.ko   /data/local/tmp/.4oot/kernelsu-quest.ko
adb push prebuilt/SukiSU_Nova.apk     /data/local/tmp/.4oot/SukiSU_Nova.apk
adb shell "chmod 755 /data/local/tmp/4oot /data/local/tmp/.4oot/4oot-root /data/local/tmp/.4oot/ksud"
adb shell "cd /data/local/tmp && rm -f 4oot.log && nohup ./4oot > 4oot.log 2>&1 &"
adb shell "tail -f /data/local/tmp/4oot.log"
```

The engine runs in about 15–45 seconds. On success the log contains:

```
[+] cred tracepoint: cred=0x... site=0x... matches=1 slide=0x... slide_ok=1
[+] helper cred=0x...
4oot root=1 uid=0 enforce=0 child_report=1 proc_uid=0
[+] caps full: CapInh=0x1ffffffffff CapPrm=0x1ffffffffff CapEff=0x1ffffffffff CapBnd=0x1ffffffffff CapAmb=0x1ffffffffff writes=5
4oot caps=full root=1 uid=0 enforce=0 child_report=1 proc_uid=0
[*] escaped adbd cgroup (..., 3 moves)
[*] joined init mount ns (...)
[.] init_module succeeded
[.] kernelsu module is live
```

Then verify root:

```bash
adb shell "su -c id"
# uid=0(root) gid=0(root) groups=0(root) context=u:r:ksu:s0
adb shell "su -c getenforce"
# Enforcing
```

How to stop it: reboot the headset. The engine deliberately parks helper processes after success, so kill the app or reboot if you want a clean state. Root is lost on reboot; run `4oot` again.

---

## How the exploit works

This section explains exactly what the two binaries do, step by step.

### 0. Target profiles

The engine knows two kernel profiles. Each profile stores unslid kernel addresses and a list of kernel text offsets:

| Profile | Build | `cfi_jump_table` | `cred_return_site` | `selinux_enforcing` | `zero_marker` | Oracle sites |
|---|---|---|---|---|---|---|
| `panther` | `4183210024500610` and `905200023201570` (Quest 3 / 3S) | `0xffffffc00943ffc0` | `0xffffffc00820b1d0` | `0xffffffc00a9431d8` | `0xffffffc00a8ed000` | 202 |
| `eureka` | `53145330037100520` | `0xffffffc0094400c0` | `0xffffffc00820b370` | `0xffffffc00a9531d8` | `0xffffffc00a8fd000` | 153 |

The addresses are 2 MB-aligned offsets from the kernel image base; the kernel link base is `0xffffffc008000000` (`cred_return_site` etc. include `0xffffffc008000000` and get the KASLR slide added at runtime).

The engine reads `ro.build.version.incremental`, `ro.product.device`, `ro.build.fingerprint` and `uname -r`. The firmware build numbers in the table are public Meta release identifiers and map to a profile. If the kernel release is not one of the verified strings the engine prints a warning and continues.

### 1. KASLR slide recovery with a perf callchain oracle

The kernel is built with random physical/virtual KASLR. The engine finds the slide without a leak using `perf_event_open`:

1. It opens a hardware perf event (`PERF_TYPE_HARDWARE`, `PERF_COUNT_HW_CPU_CYCLES`) with `sample_type = PERF_SAMPLE_IP | PERF_SAMPLE_CALLCHAIN`, `disabled`, `exclude_kernel`, `exclude_hv`, `wakeup_events = 1`, `sample_period = 1000` (retried with `1` if the kernel returns `EINVAL`). `perf_event_paranoid` is `-1` on this kernel, so this is allowed from the shell uid.
2. It loops `getuid()` syscalls and drains a 266,240-byte perf ring buffer (`PERF_RECORD_SAMPLE`). The ring gives kernel callchain frames captured on the overflow interrupt. On this kernel the probe collects 16–19 frames within a few hundred ms.
3. For every captured frame and every known kernel text offset (`oracle_sites`), it computes a candidate slide:

   `candidate = (frame + 0x3ff8000000) - site`

   and keeps only candidates that are 2 MB aligned (`candidate & 0x1fffff == 0`) and inside the KASLR window (`0x1000000000 <= candidate < 0x3000000000`).
4. Each surviving candidate adds one vote to a histogram indexed by `candidate >> 21`. The histogram bin with the most votes wins; the oracle accepts the slide only if the best bin has at least 3 votes and at least twice the votes of the second-best bin.
5. `recover_kaslr_slide` runs the oracle twice per pair and requires both results to match, up to 5 pairs. The log shows the frame count, the vote count, and the recovered slide.

The slide is later cross-checked against the cred allocation call site: `call_site - profile->cred_return_site` must equal the oracle slide.

### 2. Local listener and tracepoint discovery

The engine binds a TCP listener on `127.0.0.1:0` (ephemeral port) with backlog 512. The assigned port is passed as argument `a5` to every kernel-write attempt; the socket conversion in step 5 connects back to this loopback port.

Perf raw tracepoints are needed for heap leaks. The engine:

1. Reads `/sys/kernel/tracing/events/kmem/<name>/id` (falls back to `/sys/kernel/debug/tracing/...`).
2. Verifies the ID by opening `PERF_TYPE_TRACEPOINT` with `PERF_SAMPLE_RAW` and installing a filter with `PERF_EVENT_IOC_SET_FILTER` (`0x40082406`): `"bytes_req == 2496"` for `kmem_cache_alloc` and `"bytes_req == 8192"` for `kmalloc`.
3. If the sysfs read fails, it brute-forces IDs `1..19999` with the same verification.

On this kernel family the IDs are usually `kmem_cache_alloc = 219` and `kmalloc = 218`.

### 3. SELinux pre-toggle

Before the heavy work, the engine clears the SELinux enforcing flag in the kernel: `selinux_enforcing` at `slide + 0xffffffc00a9431d8` is currently 1, and one write attempt subtracts 1 → 0. The engine launches up to 16 attempts and polls `/sys/fs/selinux/enforce` until it reads `0`. The kernel exploit area does not require SELinux permissive, but permissive makes the later cgroup/mount/ksud steps easier. The root stage restores `1` at the very end.

If SELinux is already permissive (for example after a previous run) the engine prints `[-] selinux enforce unreadable; not writing` and continues.

### 4. Helper process and cred address leak

The engine forks a helper and re-executes itself as `/proc/self/exe credwait` with two pipes moved to fd 3 (commands) and fd 4 (status). The helper:

- pins itself to CPU 2;
- writes a 4-byte ready magic `0x52445931` on fd 4;
- reads one byte (`A`) on fd 3;
- runs `sub_21F6CC` (a hardware perf register probe: sample_regs_intr `0x1FFFFFFFF`, `getuid` loop, `setuid(getuid())`, second sample, then pick the first new kernel pointer). On some builds the soft perf register probe fails and returns 0; that is harmless;
- writes the ready magic again plus 8 bytes (the probe result);
- loops reading one command byte: `B`/`Z` produce a 96-byte `HelperStatus` packet (magic `0x50474552`), `R` starts stage 2.

To find the helper's `struct cred *` the parent arms `kmem_cache_alloc` for the helper pid **before** sending `A`:

- One perf event is opened with `perf_event_open(..., pid = helper_pid, cpu = -1, ...)` and filter `"bytes_req == 168"`.
- Running `setuid(getuid())` inside the helper calls `prepare_creds()`, which allocates a `struct cred` (`kmalloc` request 168 bytes, `bytes_alloc == 192`) from the return site at `slide + cred_return_site`.
- The parent discharges the perf ring and parses 48-byte sample records: `ptr`, `call_site`, `bytes_req`, `bytes_alloc`. It accepts a record only when `bytes_req == 168`, `bytes_alloc == 192`, `call_site == slide + cred_return_site` and `ptr >= 0xFFFFFF8000000000`.
- Exactly one match is required. The slide is recomputed from the matched call site and must agree with the oracle.

This gives the kernel virtual address of the helper's cred. The parent then sends `B` and reads the 96-byte status (not strictly required, but keeps the helper protocol in sync).

### 5. The core primitive: 32-bit kernel write via a TCPv6 socket UAF

`run_kernel_exploit_attempt(a1, a2, a3, a4, port, attempt)` performs one full exploit cycle. It can perform one or two independent 32-bit signed subtractions:

- `*(u32 *)a1 -= (u32)a2`
- if `a3 != 0`: `*(u32 *)a3 -= (u32)a4`

Observed write semantics: `cred->uid = 2000` becomes `0` with delta `2000`; SELinux `1` becomes `0` with delta `1`; capability word `0` becomes `0xFFFFFFFF` with delta `1`, and capability high word `0` becomes `0x1FF` with delta `-511`.

Steps inside one attempt:

1. **Leak 3000 TCPv6 socket addresses.** With `kmem_cache_alloc` armed for `bytes_req == 2496` (allocation size 2560), the engine creates 3000 `AF_INET6` `SOCK_STREAM` sockets with `IPV6_V6ONLY = 0` and collects `(bytes_req 2496, bytes_alloc 2560)` records from the ring. That gives the address of every `struct tcp6_sock` object. Log: `[+] leaked 3000 TCPv6 socket addresses`.
2. **Find a fully owned order-3 slab.** 32 KB slabs hold 12 objects of 2560 bytes. `sub_223104` scans the leaked address array and returns a slab base whose 32 KB block contains 12 of the leaked sockets (the engine also tracks a buddy block). The target is the first socket in that slab. Log: `[+] attempt N: target #i addr=0x... slab=0x... order=3 buddy=0`.
3. **Sanity checks.** The target must be 8-byte aligned. The engine computes `np = target + 2344`, `page = np & ~0xfff`, `np_off = np & 0xfff`, `fake = page | 0x200`, and rejects the attempt if `((np_off - 296) & 0xFFFFFFFFFFFFF1F8) != 0` (that is, the page offset must be 296 plus a multiple of 2048).
4. **Convert the target socket.** The target socket is connected to `::ffff:127.0.0.1:<port>`, then `setsockopt(IPPROTO_IPV6, IPV6_ADDRFORM, AF_INET)` converts the IPv6 socket to IPv4 in place, then `connect(AF_UNSPEC)` disconnects it, then `SO_REUSEADDR`, `bind(127.0.0.1:0)`, `listen(8)`, `getsockname`. A client socket connects to that port and `accept()` returns a child socket. `SO_LINGER {1, 0}` is set on the child. The client is closed and the target socket is closed later. Closing the child (step 8) triggers the destructor path while the slab has been reallocated with attacker data.
5. **Heap preparation.** The engine opens 512 pipes with 32 KB buffers and 512 pipes with 256 KB buffers, and 512 `AF_UNIX` `SOCK_DGRAM` socket pairs. The socket pairs are the carriers for the sprayed datagrams.
6. **Build the 32,400-byte pattern.** Over the 12 slabs at 2560-byte strides it writes `slab_base + 256` (and, when a second target address is given, also `slab_base + 512` into a second set of slots). Then it plants two fake descriptor records:

   - first record at pattern offset `0x118`: `target1 - 232`, at `+0x160` the CFI jump table pointer (`slide + profile->cfi_jump_table`), `+0x17E` = 8, `+0x1D0` = 0, `+0x1E0` = `delta1`, `+0x1E4` = 1, `+0x1F0` = 2;
   - second record at `0x218` with `target2 - 232` and `delta2`.

   The offsets are taken directly from the original exploit binary.
7. **Pin, spray, reclaim, and capture.**
   - The engine arms `kmalloc` for `bytes_req == 8192` on the target pid (`kmem_cache_alloc` 8 KB capture), keeps 30 sockets pinned in the target slab with 120 pressure sockets, then closes every socket in the target slab and the target socket itself.
   - It sends the pattern on the first 256 carrier sockets in 4 rounds as 7800-, 16000- and 32400-byte datagrams (`MSG_DONTWAIT`).
   - It closes the pressure sockets and waits for the kernel to reuse the freed 32 KB slab. With capture armed, it sends 7800-byte datagrams on carriers 256..511 in up to 12 rounds (60 µs between sends) while reading the `kmalloc` ring. It looks for an 8 KB allocation record (`bytes_req == 8192`, `bytes_alloc == 8192`) whose `ptr` is inside the target slab; when `ptr == slab_base` it logs `[+] capture: target 0x... claimed by kmalloc-8k after N sends`.
   - If the target slab is never claimed, the attempt is abandoned, and the engine forks a keeper process that holds the stale accepted child open forever, then returns failure so the next attempt can try a fresh slab. This keeps the kernel state safe.
8. **Destructor trigger and readback.** The engine closes the accepted child socket (with `SO_LINGER {1,0}`), sleeps 1 ms, and scans the carrier datagrams with `recv()` for modified data. The kernel's destructor path consumes the reallocated object; the fake descriptor's pointer (`target - 232`) and delta produce `*(u32 *)target -= delta`. The scan logs `[+] msg readback hits=1 ring hits=0` and the first mismatch (for example, expected `0x2` got `0x1`). The attempt returns success.

The primitive is probabilistic: the freed slab has to be reclaimed by the crafted allocation while the stale child is still open. In practice the write succeeds on the first attempt most of the time, and the callers retry when it does not.

### 6. Helper uid overwrite

After leaking the helper cred, the parent runs up to 16 attempts:

1. Re-arm the `kmem_cache_alloc` capture ring on the helper pid.
2. Read the helper's uid from `/proc/<pid>/status`. If it is already 0, skip the write.
3. Otherwise call the core primitive with `target1 = helper_cred + 4` (the `uid` field of `struct cred`), `delta1 = current_uid`. Result: `cred->uid = 2000 - 2000 = 0`.
4. Wait up to 250 ms for `/proc/<pid>/status` `Uid:` to become 0 or 2000 (real uid is read).
5. Send `Z` to the helper and read the 96-byte status. The helper reports: `setuid(0)` return code and errno (called once after the uid overwrite), `getresuid` values, its own uid from `/proc/self/status`, SELinux enforce, and the five capability sets parsed from `/proc/self/status` (CapInh, CapPrm, CapEff, CapBnd, CapAmb).
6. Disable the capture ring and scan for the cred allocated by `setuid(0)`. This is the new live cred installed in the helper (only one match at `cred_return_site` is accepted). Log: `[+] post-setuid cred=0x... (tracepoint=1 ...)`.
7. Root evidence: the helper reports uid 0, self SELinux enforce 0 and the parent reads SELinux enforce 0. On success the engine logs `4oot root=1 uid=0 enforce=0 child_report=1 proc_uid=0`.

The log shows the helper after the overwrite as `[helper] Z uid=0 euid=0 setuid(0)=0/0 resuid=0/0/2000 caps=...`.

### 7. Capability escalation

The helper starts with `CapInh = CapPrm = CapEff = CapAmb = 0` and `CapBnd = 0xc0`. To load a kernel module the stage needs all capabilities, so the engine writes the five 64-bit capability fields in `struct cred`:

| Field | Offset in `struct cred` |
|---|---|
| `CapInh` | `+0x28` |
| `CapPrm` | `+0x30` |
| `CapEff` | `+0x38` |
| `CapBnd` | `+0x40` |
| `CapAmb` | `+0x48` |

Each `kernel_cap_t` is two little-endian 32-bit words. The target value is `0x1FFFFFFFFFF` (all 41 capability bits, low word `0xFFFFFFFF`, high word `0x1FF`). For each field, while the helper status does not show the full value:

- compute the subtraction deltas that wrap the current word to the target:
  - `delta_lo = cur_lo + 1` (so `cur_lo - delta_lo = 0xFFFFFFFF mod 2^32`),
  - `delta_hi = cur_hi - 511` (so `cur_hi - delta_hi = 0x1FF`),
- call the core primitive with the two writes `(cred + off, delta_lo)` and `(cred + off + 4, delta_hi)`, attempt id `16 * attempt + 100 + field`,
- poll the helper status up to 49 times every 5 ms, then retry up to 8 times.

Every write attempt uses a fresh slab and the same capture/readback flow. The log shows one line per field, for example:

```
[*] caps: CapEff target=0x...7b78/0x...7b7c cur=0/0 want=0xffffffff/0x1ff delta=0x1/0xfffffe01
[+] caps: CapEff = 0xffffffff/0x1ff
```

When all five fields equal `0x1FFFFFFFFFF` and the helper is still uid 0 with SELinux permissive, the engine logs `4oot caps=full root=1 uid=0 enforce=0 child_report=1 proc_uid=0`.

### 8. Stage 2: cgroup escape, mount namespace, and root stage launch

The parent sends `R` to the helper and parks forever. The helper runs the stage-2 code:

1. Reads `/proc/self/cgroup` and writes its tid into 18 `cgroup.procs` files (`/sys/fs/cgroup/uid_0/cgroup.procs`, `/sys/fs/cgroup/uid_1000/cgroup.procs`, `/sys/fs/cgroup/uid_2000/cgroup.procs`, `/sys/fs/cgroup/cgroup.procs`, `/dev/cpuset/cgroup.procs`, `/dev/blkio/cgroup.procs`, and the rest of the table). In a successful run 3 moves succeed: `/sys/fs/cgroup/cgroup.procs`, `/dev/cpuset/cgroup.procs`, `/dev/blkio/cgroup.procs`. If none succeed, it remounts `/sys/fs/cgroup` read-write and retries.
2. Opens `/proc/1/ns/mnt` with `O_CLOEXEC` and calls `setns(fd, CLONE_NEWNS)` to join init's mount namespace.
3. Sets `PATH`, `4oot_STAGE_DIR=/data/local/tmp/.4oot`, `4oot_KMI=android12-5.10`, and `4OOT_LIVE_ROOT_STAGE=1`.
4. Forks. The child closes fds 3 and 4 and `execv("/data/local/tmp/.4oot/4oot-root")`. The parent waits until the child exits or `/system/bin/su` appears, logs `[+] 4oot stage complete; parking`, writes `"1"` to `/sys/fs/selinux/enforce` (restores Enforcing), and parks.

The helper process has uid 0 and full capabilities, so the exec'd `4oot-root` runs as root with all capabilities at the stage start.

### 9. Root stage (`4oot-root`)

`4oot-root` is a Rust PIE executable. Its phases:

- **Phase 0** — log the stage start, verify uid is 0, print the environment.
- **Phase 1** — trace/announce the AF_UNIX helper socket paths (`/sud.sock`, abstract `\04oot_sud`). These are diagnostic lines; the real `su` comes from KernelSU.
- **Phase 2 — load KernelSU in-process.** This is the step that makes root real:
  1. Read `/data/local/tmp/.4oot/kernelsu-quest.ko`.
  2. **Patch the vermagic.** The module was built with a plain kernel release, while the running kernel release has a vendor suffix (for example `5.10.252-<vendor>`). The stage reads `/proc/sys/kernel/osrelease`, finds the `vermagic=` entry in the ELF `.modinfo` section, keeps the flags suffix from the old value (`" SMP preempt mod_unload modversions aarch64"`), builds `<running release> SMP preempt mod_unload modversions aarch64`, and replaces the entry. The new string is 65 bytes, longer than the 51-byte original, so the stage writes a new `.modinfo` section to the end of the file and updates the section header's `sh_offset` and `sh_size`.
  3. **Resolve kernel symbols.** The module imports 253 kernel symbols (SELinux internals, `kallsyms_lookup_name`, CFI helpers, memory and locking helpers, etc.), many of which are not exported to modules and would cause `Unknown symbol` (`ENOENT`) from the module loader. The stage sets `/proc/sys/kernel/kptr_restrict` to 0 (this kernel ships with value 2, which hides all addresses even from root), parses `/proc/kallsyms` (about 240,000 symbols), and rewrites every `SHN_UNDEF` entry in the module's `.symtab` into an absolute symbol (`SHN_ABS`, `st_value = resolved address`). The kernel module loader then skips symbol lookup for those entries and applies relocations against the absolute addresses. The original `kptr_restrict` value is restored immediately after reading `/proc/kallsyms`.
  4. Call `init_module` (arm64 syscall 105) with the patched module and parameters `"allow_shell=1"`. On success it waits up to 20 seconds for `/sys/module/kernelsu` or `kernelsu` in `/proc/modules` and logs `[.] kernelsu module is live`. On failure it dumps new `/dev/kmsg` records to the log and falls back.
  5. Fallback: run `ksud late-load --kmi android12-5.10 --package-name tir.am.isu --allow-shell` using `/data/adb/ksud` if present, otherwise `/data/local/tmp/.4oot/ksud`; then run `ksud install` if `/data/adb/ksud` was missing.
- **Phase 3** — call `ksud late-load` again for compatibility (logs `kernelsu module registered`).
- **Phase 4** — manager setup: `ksud manager set-enabled` for the two allowlist entries, `pm install -r -g /data/local/tmp/.4oot/SukiSU_Nova.apk` (the APK is in the stage dir when `/SukiSU_Nova.apk` does not exist), then `pm grant tir.am.isu android.permission.WRITE_SECURE_SETTINGS`.
- **Phase 5** — probe `/system/bin/su` (now a KernelSU `su` created by `ksud install`), fall back to `/data/local/tmp/su`, then the local socket. The probe command uses `su id -u`; this KernelSU `su` prints its usage for `-u`, so the probe logs a non-zero result and the stage continues. Root is already active at this point.
- **Phase 6** — sepolicy patches via `ksud sepolicy patch`: `permissive ksu`, `allow ksu appdomain process ptrace`, `allow ksu appdomain process getsched`, `allow ksu appdomain process setsched`.
- **Phase 7** — set `persist.adb.tcp.port 5555` (may fail on user builds) and `settings put global adb_wifi_enabled 1`.
- **Phase 8** — `ksud zygisk on`; touch `/data/adb/.4oot_zygisk_rebooted`; boot animation script; `ksud zygisk soft-reboot`.
- **Phase 9** — copy `/sys/fs/pstore` into `/pstore_capture.txt`, log the stage summary, `sync`.

After the module loads, the kernel's `su` compatibility path handles `/system/bin/su`. With `allow_shell=1`, `adb shell su -c id` returns `uid=0(root) context=u:r:ksu:s0` with full capabilities while SELinux stays Enforcing.

### 10. SELinux and persistence

- The exploit only disables SELinux enforcing temporarily. After `4oot-root` finishes, the stage-2 parent writes `1` back to `/sys/fs/selinux/enforce` and the headset returns to `Enforcing` with root still working.
- The KernelSU module is loaded into memory only. A reboot removes it, restores SELinux enforcing, and removes root. Run `4oot` again after a reboot.

---

## Adaptations and known quirks

- The firmware builds in the profile table are mapped to their profile (build and fingerprint checks).
- Kernel release is logged, with a warning for unverified releases.
- Engine linked `-static` (NDK r28 `-static-pie` segfaults on this device).
- Perf tracepoint discovery falls back to scanning IDs 1..19999; the filter ioctl is `0x40082406`.
- The loopback listener port is passed to the attempt instead of a hardcoded CPU number.
- Helper protocol and fd setup fixed (`dup2` to fd 3/4 must not close fd 4 afterward).
- Cred tracepoint is opened on the helper pid before `A`; the post-setuid capture ring stays armed through `Z`; the helper `Z` path calls `setuid(0)` exactly once.
- Capability parsing uses the exact `/proc/self/status` keys (`CapInh:` etc.); the capability attempt ids are `16 * attempt + 100 + field`.
- Root stage is a standalone PIE executable (previously the Rust build was only a shared library, which crashed when exec'd).
- Module loading adds the ELF vermagic relocation and `/proc/kallsyms` symbol resolution steps, and temporarily sets `kptr_restrict` to 0.
- `ksud`/APK paths fall back to `/data/local/tmp/.4oot/` when `/data/adb/ksud` or `/SukiSU_Nova.apk` are missing.
- Known cosmetic issues: `ksud manager set-enabled` uses old CLI arguments and fails (`unexpected argument`), and the su probe runs `su id -u` (this `su` rejects `-u`). Neither affects root, because the module loads with `allow_shell=1`.

---

## License

The project code is released under the MIT License. See [LICENSE](LICENSE). You can use, change, share, or sell it, as long as the copyright notice stays in the copies. The third-party binaries in `prebuilt/` keep their own licenses.

---

## Credits

- **Tiramisu** — the original exploit research, offsets, and chain for Meta Quest 3 / 3S. `4oot` is a reconstruction of that work for Android 14 / kernel 5.10. Many thanks to the Tiramisu authors and everyone who documented the socket primitive, the perf callchain oracle, and the KernelSU load steps.
- **KernelSU / SukiSU** — `ksud`, `kernelsu-quest.ko`, and `SukiSU_Nova.apk` come from the KernelSU and SukiSU projects.
- **SUSFS** — `susfs_module.zip` comes from the SUSFS project. It is not needed for the root chain in this release.
- **Frida** — `tmsvc` is a Frida-based helper. It is not needed for the root chain in this release.

These third-party binaries are included unchanged so the package is ready to use. Check their licenses before redistribution.
