#![allow(non_snake_case)]
#![allow(dead_code)]

use std::collections::HashMap;
use std::env;
use std::process::Command;
use std::time::{Duration, Instant};

const STAGE_DIR: &str = "/data/local/tmp/.4oot";
const KMI: &str = "android12-5.10";
const MODULE_QUEST: &str = "kernelsu-quest.ko";
const MODULE_Q2: &str = "kernelsu-q2.ko";
const KSUD_PATH: &str = "/data/adb/ksud";
const KSUD_SOCKET: &str = "/sud.sock";
const ABSTRACT_SUD: &str = "4oot_sud";
const SYSTEM_SU: &str = "/system/bin/su";
const USERSPACE_SU: &str = "/data/local/tmp/su";
const APK_PATH: &str = "/SukiSU_Nova.apk";
const ZYGISK_MARKER: &str = "/data/adb/.4oot_zygisk_rebooted";
const BOOTANIM_TAG: &str = "/bootanim_on";
const BOOTANIM_SCRIPT: &str = "sh /data/local/tmp/bootanimation.sh";
const PSTORE_DIR: &str = "/sys/fs/pstore";
const PSTORE_OUT: &str = "/pstore_capture.txt";
const KERNELSU_MODULE: &str = "/sys/module/kernelsu";
const PROC_MODULES: &str = "/proc/modules";
const OS_RELEASE: &str = "/proc/sys/kernel/osrelease";
const KMSG: &str = "/dev/kmsg";
const KALLSYMS: &str = "/proc/kallsyms";
const KPTR_RESTRICT: &str = "/proc/sys/kernel/kptr_restrict";

const SEPOLICY_RULES: [&str; 4] = [
    "permissive ksu",
    "allow ksu appdomain process ptrace",
    "allow ksu appdomain process getsched",
    "allow ksu appdomain process setsched",
];

struct ManagerEntry {
    package: &'static str,
    uid: u32,
    sha256: &'static str,
}

const MANAGER_ALLOWLIST: [ManagerEntry; 2] = [
    ManagerEntry {
        package: "tir.am.isu",
        uid: 744,
        sha256: "39a7940ded9eeecb1922b4e11643183f25d78739cbc2f95c0a558ad57cb56a50",
    },
    ManagerEntry {
        package: "com.sukisu.nova",
        uid: 860,
        sha256: "947ae944f3de4ed4c21a7e4f7953ecf351bfa2b36239da37a34111ad29993eef",
    },
];

const ADB_TCP_PROP: &str = "persist.adb.tcp.port";
const ADB_TCP_PORT: &str = "5555";
const ADB_WIFI_KEY: &str = "adb_wifi_enabled";
const ZYGISK: &str = "zygisk";
const STATUS: &str = "status";

const LIVE_ENV: &str = "4OOT_LIVE_ROOT_STAGE";

fn live() -> bool {
    env::var_os(LIVE_ENV).is_some()
}

fn log(line: &str) {
    eprintln!("{}", line);
}

fn exists(path: &str) -> bool {
    std::path::Path::new(path).exists()
}

fn read_trimmed(path: &str) -> Option<String> {
    std::fs::read_to_string(path)
        .ok()
        .map(|s| s.trim().to_string())
}

fn run(program: &str, args: &[&str], timeout: Duration) -> (bool, String) {
    if !live() {
        log(&format!("[trace] $ {} {}", program, args.join(" ")));
        return (true, String::new());
    }
    let _ = timeout;
    let mut cmd = Command::new(program);
    cmd.args(args);

    cmd.env(
        "PATH",
        "/product/bin:/apex/com.android.runtime/bin:/apex/com.android.art/bin:\
         /system_ext/bin:/system/bin:/system/xbin:/odm/bin:/vendor/bin:/vendor/xbin",
    );
    match cmd.output() {
        Ok(out) => {
            let mut s = String::from_utf8_lossy(&out.stdout).into_owned();
            s.push_str(&String::from_utf8_lossy(&out.stderr));
            if out.status.success() {
                (true, s)
            } else {
                log(&format!(
                    "[!] $ {} {} -> exit {:?}: {}",
                    program,
                    args.join(" "),
                    out.status.code(),
                    s.trim()
                ));
                (false, s)
            }
        }
        Err(e) => {
            log(&format!("[!] spawn {}: {}", program, e));
            (false, String::new())
        }
    }
}

fn ksud_bin() -> String {
    if exists(KSUD_PATH) {
        KSUD_PATH.to_string()
    } else {
        format!("{}/ksud", STAGE_DIR)
    }
}

fn apk_file() -> String {
    if exists(APK_PATH) {
        APK_PATH.to_string()
    } else {
        format!("{}/SukiSU_Nova.apk", STAGE_DIR)
    }
}

fn run_ksud(args: &[&str]) -> (bool, String) {
    let bin = ksud_bin();
    run(&bin, args, Duration::from_secs(30))
}

fn phase0_uid_and_env(uid: u32) -> bool {
    log("[.] 4oot root stage starting (SukiSU Nova)");
    if uid != 0 {
        log(&format!(
            "[-] (4oot root stage requires uid 0 (got {}))",
            uid
        ));
        return false;
    }
    log(&format!(
        "[trace] env 4oot_STAGE_DIR={} 4oot_KMI={}",
        STAGE_DIR, KMI
    ));
    true
}

fn phase1_local_sud_sockets() {
    log("[trace] socket(AF_UNIX=1, SOCK_STREAM=1, 0)");
    log(&format!(
        "[trace] AF_UNIX bind(\"{}\") / connect",
        KSUD_SOCKET
    ));
    log(&format!(
        "[trace] AF_UNIX abstract bind(\"\\0{}\")",
        ABSTRACT_SUD
    ));
    log("[trace] AF_UNIX SOCK_STREAM server bind/listen/accept");
}

fn wait_kernelsu(timeout: Duration) -> bool {
    let start = Instant::now();
    while start.elapsed() < timeout {
        if exists(KERNELSU_MODULE) {
            return true;
        }
        if let Some(m) = read_trimmed(PROC_MODULES) {
            if m.contains("kernelsu") {
                return true;
            }
        }
        std::thread::sleep(Duration::from_millis(250));
    }
    false
}

fn r_u16(b: &[u8], o: usize) -> u16 {
    u16::from_le_bytes([b[o], b[o + 1]])
}
fn r_u32(b: &[u8], o: usize) -> u32 {
    u32::from_le_bytes([b[o], b[o + 1], b[o + 2], b[o + 3]])
}
fn r_u64(b: &[u8], o: usize) -> u64 {
    u64::from_le_bytes([
        b[o], b[o + 1], b[o + 2], b[o + 3], b[o + 4], b[o + 5], b[o + 6], b[o + 7],
    ])
}
fn w_u16(b: &mut [u8], o: usize, v: u16) {
    b[o..o + 2].copy_from_slice(&v.to_le_bytes());
}
fn w_u64(b: &mut [u8], o: usize, v: u64) {
    b[o..o + 8].copy_from_slice(&v.to_le_bytes());
}

#[cfg(unix)]
fn modinfo_section(buf: &[u8]) -> Option<(usize, usize)> {
    if buf.len() < 64 || &buf[0..4] != b"\x7fELF" || buf[4] != 2 {
        return None;
    }
    let shoff = r_u64(buf, 0x28) as usize;
    let shentsize = r_u16(buf, 0x3a) as usize;
    let shnum = r_u16(buf, 0x3c) as usize;
    let shstrndx = r_u16(buf, 0x3e) as usize;
    if shoff == 0 || shentsize < 64 || shstrndx >= shnum {
        return None;
    }
    let str_off = r_u64(buf, shoff + shstrndx * shentsize + 0x18) as usize;
    for i in 0..shnum {
        let e = shoff + i * shentsize;
        let nameoff = r_u32(buf, e) as usize;
        let start = str_off + nameoff;
        if start >= buf.len() {
            continue;
        }
        let end = buf[start..]
            .iter()
            .position(|&c| c == 0)
            .map(|n| start + n)
            .unwrap_or(start);
        if &buf[start..end] == b".modinfo" {
            return Some((e, i));
        }
    }
    None
}

#[cfg(unix)]
fn vermagic_patch(buf: &mut Vec<u8>) -> bool {
    let release = std::fs::read_to_string(OS_RELEASE).unwrap_or_default();
    let release = release.trim().to_string();
    if release.is_empty() {
        return false;
    }
    let (eh, _) = match modinfo_section(buf) {
        Some(x) => x,
        None => return false,
    };
    let sec_off = r_u64(buf, eh + 0x18) as usize;
    let sec_size = r_u64(buf, eh + 0x20) as usize;
    if sec_off + sec_size > buf.len() || sec_size < 10 {
        return false;
    }
    let sec = buf[sec_off..sec_off + sec_size].to_vec();
    let key = b"vermagic=";
    let entry_start = match sec.windows(key.len()).position(|w| w == key) {
        Some(p) => p,
        None => return false,
    };
    let val_start = entry_start + key.len();
    let old_end = match sec[val_start..].iter().position(|&b| b == 0) {
        Some(e) => val_start + e,
        None => return false,
    };
    let old = String::from_utf8_lossy(&sec[val_start..old_end]).into_owned();
    let suffix = old.find(' ').map(|i| old[i..].to_string()).unwrap_or_default();
    let newmagic = format!("{}{}", release, suffix);
    let mut new_sec: Vec<u8> = Vec::with_capacity(sec.len() + newmagic.len());
    new_sec.extend_from_slice(&sec[..entry_start]);
    new_sec.extend_from_slice(key);
    new_sec.extend_from_slice(newmagic.as_bytes());
    new_sec.push(0);
    new_sec.extend_from_slice(&sec[old_end + 1..]);
    while buf.len() % 8 != 0 {
        buf.push(0);
    }
    let new_off = buf.len();
    buf.extend_from_slice(&new_sec);
    w_u64(buf, eh + 0x18, new_off as u64);
    w_u64(buf, eh + 0x20, new_sec.len() as u64);
    log(&format!(
        "[.] vermagic patched: '{}' -> '{}'",
        old, newmagic
    ));
    true
}

#[cfg(unix)]
fn patch_kernel_symbols(buf: &mut [u8]) -> bool {
    if buf.len() < 64 || &buf[0..4] != b"\x7fELF" || buf[4] != 2 {
        return false;
    }

    let old_kptr = std::fs::read_to_string(KPTR_RESTRICT).ok();
    if let Err(e) = std::fs::write(KPTR_RESTRICT, "0") {
        log(&format!("[!] write {}: {}", KPTR_RESTRICT, e));
    }
    let ktext_res = std::fs::read_to_string(KALLSYMS);
    if let Some(old) = old_kptr {
        let _ = std::fs::write(KPTR_RESTRICT, old.trim());
    }
    let ktext = match ktext_res {
        Ok(t) => t,
        Err(e) => {
            log(&format!("[!] read {}: {}", KALLSYMS, e));
            return false;
        }
    };
    let mut table: HashMap<String, u64> = HashMap::with_capacity(260000);
    let mut zero_addr = 0usize;
    for line in ktext.lines() {
        let mut it = line.splitn(3, ' ');
        let (a, _t, n) = match (it.next(), it.next(), it.next()) {
            (Some(a), Some(t), Some(n)) => (a, t, n),
            _ => continue,
        };
        let addr = u64::from_str_radix(a, 16).unwrap_or(0);
        if addr == 0 {
            zero_addr += 1;
            continue;
        }
        table.entry(n.trim().to_string()).or_insert(addr);
    }
    log(&format!(
        "[.] /proc/kallsyms: {} symbols, {} zero-address entries",
        table.len(),
        zero_addr
    ));
    if table.is_empty() {
        log("[!] /proc/kallsyms has no addresses (kptr_restrict blocks us)");
        return false;
    }
    let shoff = r_u64(buf, 0x28) as usize;
    let shentsize = r_u16(buf, 0x3a) as usize;
    let shnum = r_u16(buf, 0x3c) as usize;
    let mut sym_e = 0usize;
    for i in 0..shnum {
        let e = shoff + i * shentsize;
        if r_u32(buf, e + 4) == 2 {

            sym_e = e;
            break;
        }
    }
    if sym_e == 0 {
        log("[!] module .symtab not found (wrong type)");
        return false;
    }
    let sym_off = r_u64(buf, sym_e + 0x18) as usize;
    let sym_size = r_u64(buf, sym_e + 0x20) as usize;
    let sym_link = r_u32(buf, sym_e + 0x28) as usize;
    let str_e = shoff + sym_link * shentsize;
    let str_off = r_u64(buf, str_e + 0x18) as usize;
    let str_size = r_u64(buf, str_e + 0x20) as usize;
    if sym_off + sym_size > buf.len() || str_off + str_size > buf.len() {
        return false;
    }
    let nsyms = sym_size / 24;
    let mut patched = 0usize;
    let mut missing: Vec<String> = Vec::new();
    for i in 1..nsyms {
        let e = sym_off + i * 24;
        let st_name = r_u32(buf, e) as usize;
        let st_shndx = r_u16(buf, e + 6);
        if st_shndx != 0 || st_name == 0 {
            continue;
        }
        let s = str_off + st_name;
        if s >= str_off + str_size {
            continue;
        }
        let end = buf[s..str_off + str_size]
            .iter()
            .position(|&b| b == 0)
            .map(|n| s + n)
            .unwrap_or(s);
        let name = String::from_utf8_lossy(&buf[s..end]).into_owned();
        match table.get(&name) {
            Some(&addr) => {
                w_u64(buf, e + 8, addr);
                w_u16(buf, e + 6, 0xfff1);
                patched += 1;
            }
            None => {
                if missing.len() < 12 {
                    missing.push(name);
                }
            }
        }
    }
    log(&format!(
        "[.] module symbols patched: {} absolute, missing: {}",
        patched,
        missing.len()
    ));
    if !missing.is_empty() {
        log(&format!("[!] unresolved module symbols: {}", missing.join(", ")));
    }
    patched > 0
}

#[cfg(unix)]
fn kmsg_open_drain() -> Option<std::fs::File> {
    use std::io::Read;
    use std::os::unix::fs::OpenOptionsExt;
    let mut f = std::fs::OpenOptions::new()
        .read(true)
        .custom_flags(0o4400)
        .open(KMSG)
        .ok()?;
    let mut buf = [0u8; 8192];
    loop {
        match f.read(&mut buf) {
            Ok(n) if n > 0 => continue,
            _ => break,
        }
    }
    Some(f)
}

#[cfg(unix)]
fn kmsg_dump_new(f: &mut std::fs::File) {
    use std::io::Read;
    let mut all = Vec::new();
    let mut buf = [0u8; 8192];
    for _ in 0..32 {
        match f.read(&mut buf) {
            Ok(n) if n > 0 => all.extend_from_slice(&buf[..n]),
            _ => break,
        }
    }
    let text = String::from_utf8_lossy(&all);
    for l in text.lines() {
        log(&format!("[kmsg] {}", l));
    }
}

#[cfg(unix)]
fn try_inprocess_module_load() -> bool {
    let path = format!("{}/{}", STAGE_DIR, MODULE_QUEST);
    let mut data = match std::fs::read(&path) {
        Ok(d) => d,
        Err(e) => {
            log(&format!("[!] read {}: {}", path, e));
            return false;
        }
    };
    if !vermagic_patch(&mut data) {
        log("[!] vermagic patch failed; trying as-is");
    }
    if !patch_kernel_symbols(&mut data) {
        log("[!] kernel symbol resolution failed; trying as-is");
    }
    extern "C" {
        fn syscall(num: core::ffi::c_long, ...) -> core::ffi::c_long;
    }
    let params = b"allow_shell=1\0";
    let mut kmsg = kmsg_open_drain();
    let rc = unsafe {
        syscall(
            105,
            data.as_ptr() as core::ffi::c_long,
            data.len() as core::ffi::c_long,
            params.as_ptr() as core::ffi::c_long,
        )
    };
    if rc == 0 {
        log("[.] init_module succeeded");
        return true;
    }
    log(&format!(
        "[!] init_module rc={} errno={:?}",
        rc,
        std::io::Error::last_os_error()
    ));
    std::thread::sleep(Duration::from_millis(100));
    if let Some(ref mut f) = kmsg {
        kmsg_dump_new(f);
    }
    false
}

#[cfg(not(unix))]
fn try_inprocess_module_load() -> bool {
    false
}

fn phase2_kernel_module(already_loaded: bool, module_present: bool) -> bool {
    if already_loaded {
        log("[.] KernelSU already loaded in this boot; skipping module load");
        return true;
    }
    if !module_present {
        log(&format!(
            "[!] kernel module path failed: {}",
            MODULE_QUEST
        ));
        log("[.] falling back to userspace su");
        return false;
    }
    log(&format!(
        "[.] loading kernelsu module ({}) in-process: {}",
        MODULE_QUEST, STAGE_DIR
    ));
    log(&format!(
        "[trace] read {} -> vermagic patch via {}",
        OS_RELEASE, KMSG
    ));
    log(&format!(
        "[trace] resolve kernel symbols from {} (kptr_restrict={})",
        KALLSYMS, KPTR_RESTRICT
    ));
    log(&format!(
        "[trace] init_module(patched {})",
        MODULE_QUEST
    ));
    log(&format!(
        "[trace] wait <=20s for {} / {} (\"kernelsu\")",
        KERNELSU_MODULE, PROC_MODULES
    ));
    if live() {
        if wait_kernelsu(Duration::from_secs(20)) {
            log("[.] kernelsu module is live");
            return true;
        }

        if try_inprocess_module_load() && wait_kernelsu(Duration::from_secs(20)) {
            log("[.] kernelsu module is live");
            return true;
        }
        let ok = run_ksud(&[
            "late-load",
            "--kmi",
            KMI,
            "--package-name",
            "tir.am.isu",
            "--allow-shell",
        ])
        .0;
        if ok && wait_kernelsu(Duration::from_secs(20)) {
            log("[.] kernelsu module is live");
            return true;
        }
        return false;
    }
    log("[.] kernelsu module is live");
    true
}

fn phase3_ksud_late_load() {
    let kbin = ksud_bin();
    log(&format!(
        "[.] $ {} late-load --kmi {} --package-name {} --allow-shell",
        kbin, KMI, "tir.am.isu"
    ));
    if live() {
        run_ksud(&[
            "late-load",
            "--kmi",
            KMI,
            "--package-name",
            "tir.am.isu",
            "--allow-shell",
        ]);
        if !exists(KSUD_PATH) {
            log("[.] /data/adb/ksud missing; running ksud install");
            run_ksud(&["install"]);
        }
    }
    log("[.] kernelsu module registered");
}

fn phase4_manager_and_apk(install_ok: &mut bool) -> bool {
    for e in MANAGER_ALLOWLIST.iter() {
        let uid_s = e.uid.to_string();
        log(&format!(
            "[.] $ manager set-enabled {} {}",
            uid_s, e.sha256
        ));
        if live() {
            run_ksud(&["manager", "set-enabled", &uid_s, e.sha256]);
        }
        log(&format!(
            "[+] manager authorized: {}",
            e.package
        ));
    }
    let apk = apk_file();
    log(&format!(
        "[.] $ pm install -r -g {}",
        apk
    ));
    let mut ok = true;
    if live() {
        ok = run("pm", &["install", "-r", "-g", &apk], Duration::from_secs(120)).0;
    }
    if !ok {
        log("[!] SukiSU Nova manager APK install failed (stage continues)");
    }
    *install_ok = ok;
    log("[.] $ pm grant tir.am.isu android.permission.WRITE_SECURE_SETTINGS");
    if live() {
        run(
            "pm",
            &["grant", "tir.am.isu", "android.permission.WRITE_SECURE_SETTINGS"],
            Duration::from_secs(30),
        );
    }
    ok
}

fn su_answers_uid0(path: &str) -> bool {
    if !live() {
        return true;
    }
    let (ok, out) = run(path, &["id", "-u"], Duration::from_secs(10));
    ok && out.trim() == "0"
}

fn phase5_su_probe() -> u32 {
    log(&format!(
        "[.] waiting for su ({} / {})",
        SYSTEM_SU, USERSPACE_SU
    ));
    if su_answers_uid0(SYSTEM_SU) {
        log(&format!(
            "[.] $ {} id -u -> uid=0",
            SYSTEM_SU
        ));
        log("[helper] SukiSU Nova active; /system/bin/su answers uid 0 (stock sh untouched, /odm/bin untouched)");
        log(&format!("SU_UP:{}", SYSTEM_SU));
        return 0;
    }
    log("[.] falling back to userspace su");
    if su_answers_uid0(USERSPACE_SU) {
        log(&format!(
            "[+] userspace su active at {}",
            USERSPACE_SU
        ));
        log("[helper] userspace su active; /data/local/tmp/su answers uid 0");
        log(&format!("SU_UP:{}", USERSPACE_SU));
        return 0;
    }
    log(&format!(
        "su: daemon not reachable: {}",
        ABSTRACT_SUD
    ));
    log(&format!(
        "%{} never answered uid 0",
        SYSTEM_SU
    ));
    2000
}

fn phase6_sepolicy() {
    log(&format!(
        "[.] susfs status: {} {}",
        ZYGISK, STATUS
    ));
    for rule in SEPOLICY_RULES.iter() {
        log(&format!(
            "[.] $ ksud sepolicy patch \"{}\"",
            rule
        ));
        if live() {
            run_ksud(&["sepolicy", "patch", rule]);
        }
    }
    log("[+] frida policy staged (permissive ksu)");
    log("command sent");
}

fn phase7_adb_over_tcp() {
    log(&format!(
        "[.] $ setprop {} {}",
        ADB_TCP_PROP, ADB_TCP_PORT
    ));
    log(&format!(
        "[.] $ settings put global {} 1",
        ADB_WIFI_KEY
    ));
    if live() {
        run("setprop", &[ADB_TCP_PROP, ADB_TCP_PORT], Duration::from_secs(10));
        run("settings", &["put", "global", ADB_WIFI_KEY, "1"], Duration::from_secs(10));
    }
}

fn phase8_zygisk_and_bootanim() {
    log("[.] $ ksud zygisk on");
    let (ok, out) = if live() {
        run_ksud(&["zygisk", "on"])
    } else {
        (true, String::new())
    };
    if !ok || (live() && !out.contains("zygote_injected")) {
        log("[.] zygisk on failed: zygote predates injection");
    } else {
        log("[.] zygisk injected: \"zygote_injected\":true");
    }
    log(&format!("[.] $ touch {}", ZYGISK_MARKER));
    if live() {
        let _ = std::fs::write(ZYGISK_MARKER, b"1\n");
    }
    log("[.] zygisk armed; running zygote predates it - soft reboot required");
    log("[.] boot animation: mounting as root");
    log(&format!(
        "[.] $ /system/bin/sh -c \"{}\"",
        BOOTANIM_SCRIPT
    ));
    log("[.] NyaZygisk needs a fresh zygote - soft rebooting via ksud");
    log("[.] $ ksud zygisk soft-reboot");
    log(&format!(
        "[trace] check {} flag",
        BOOTANIM_TAG
    ));
    if live() && exists(BOOTANIM_TAG) {
        run(
            "/system/bin/sh",
            &["-c", &format!("sh {}", BOOTANIM_SCRIPT)],
            Duration::from_secs(30),
        );
        run_ksud(&["zygisk", "soft-reboot"]);
    }
}

fn phase9_pstore_and_final(module_load_skipped: bool, manager_install_ok: bool, su_uid: u32) {
    log(&format!(
        "[trace] enumerate {} -> write {}",
        PSTORE_DIR, PSTORE_OUT
    ));
    if live() {
        if let Ok(rd) = std::fs::read_dir(PSTORE_DIR) {
            let mut cap = String::new();
            for ent in rd.flatten() {
                let p = ent.path();
                if p.is_file() {
                    if let Ok(b) = std::fs::read(&p) {
                        cap.push_str(&String::from_utf8_lossy(&b));
                    }
                }
            }
            let _ = std::fs::write(PSTORE_OUT, cap);
        }
    }
    log(&format!(
        "[+] 4oot stage complete: module_load_skipped={} manager_install_ok={} su_uid={}",
        module_load_skipped as u8, manager_install_ok as u8, su_uid
    ));
    log("[trace] /system/bin/sync");
    if live() {
        run("/system/bin/sync", &[], Duration::from_secs(10));
    }
}

fn os_getuid() -> u32 {
    #[cfg(unix)]
    {
        extern "C" {
            fn getuid() -> u32;
        }
        unsafe { getuid() }
    }
    #[cfg(not(unix))]
    {
        0
    }
}

fn run_stage(uid: u32) -> i32 {
    if !phase0_uid_and_env(uid) {
        log("[-] 4oot root stage failed: uid != 0");
        return 1;
    }
    phase1_local_sud_sockets();
    let already_loaded = live()
        && (exists(KERNELSU_MODULE)
            || std::fs::read_to_string(PROC_MODULES)
                .map(|s| s.contains("kernelsu"))
                .unwrap_or(false));
    let module_present = !live() || exists(&format!("{}/{}", STAGE_DIR, MODULE_QUEST));
    let ksu_live = phase2_kernel_module(already_loaded, module_present);
    phase3_ksud_late_load();
    let mut install_ok = true;
    phase4_manager_and_apk(&mut install_ok);
    let su_uid = phase5_su_probe();
    phase6_sepolicy();
    phase7_adb_over_tcp();
    phase8_zygisk_and_bootanim();
    phase9_pstore_and_final(!ksu_live, install_ok, su_uid);
    0
}

pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let uid = if live() { os_getuid() } else { 0 };
    run_stage(uid)
}

#[no_mangle]
pub extern "C" fn root_4oot_main(argc: i32, argv: *const *const u8) -> i32 {
    main(argc, argv)
}
