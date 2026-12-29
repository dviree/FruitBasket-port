// Where the game's modules lie in memory, and how much free room each has at its end. Only reads. For the port: phoned's code
// goes into the free end of a module (spring.inc, ctl.inc), whose place is this game update's. SPDX-License-Identifier: GPL-3.0-or-later
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/param.h>
#include <sys/sysctl.h>
#include <sys/user.h>
#include <ps5/kernel.h>
#include <ps5/mdbg.h>
#define LO 0x7f000000ull
#define HI 0x90000000ull
static FILE *g;
static void P(const char *f, ...) {
    char b[600]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
    fputs(b, stdout); fflush(stdout); if (g) { fputs(b, g); fflush(g); }
}
static pid_t game(void) {
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PROC, 0}; size_t n = 0; uint8_t *b, *p; pid_t r = -1;
    if (sysctl(mib, 4, NULL, &n, NULL, 0) || !(b = malloc(n))) return -1;
    if (!sysctl(mib, 4, b, &n, NULL, 0))
        for (p = b; p < b + n;) {
            struct kinfo_proc *k = (void *)p; if (k->ki_structsize <= 0) break;
            p += k->ki_structsize;
            if (k->ki_pid > 0 && !strncmp(k->ki_comm, "eboot.bin", 9)) { P("game pid %d stat %d\n", (int)k->ki_pid, (int)k->ki_stat); if (k->ki_stat != 4) r = k->ki_pid; }
        }
    free(b); return r;
}
int main(void) {
    static const char *const NAME[] = {"libSceNpCppWebApi.prx", "libSceNpToolkit2.prx", "libc.prx", "libSceFios2.prx"};
    g = fopen("/data/fruitbasket/probe.log", "w");
    P("== probe 1\n");
    pid_t pid = game();
    if (pid <= 0) { P("the game does not run\n== end\n"); if (g) fclose(g); return 0; }
    for (unsigned i = 0; i < sizeof NAME / sizeof *NAME; i++) {
        uint32_t h = 0; int r = kernel_dynlib_handle(pid, NAME[i], &h);
        P("%s: %s", NAME[i], r ? "not loaded\n" : ""); if (!r) P("base %#lx\n", (long)kernel_dynlib_mapbase_addr(pid, h));
    }
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_VMMAP, (int)pid}; size_t len = 0; char *b = NULL;
    if (sysctl(mib, 4, NULL, &len, NULL, 0) || !len || !(b = malloc(len += len / 4)) || sysctl(mib, 4, b, &len, NULL, 0)) { P("no memory map\n== end\n"); if (g) fclose(g); return 0; }
    static uint8_t pg[0x1000]; int shown = 0; size_t need = offsetof(struct kinfo_vmentry, kve_protection) + sizeof(int);
    for (size_t o = 0; o + need <= len;) {
        const struct kinfo_vmentry *e = (const void *)(b + o);
        if (e->kve_structsize < (int)need || o + (size_t)e->kve_structsize > len) break;
        size_t room = (size_t)e->kve_structsize; uint64_t s = e->kve_start, z = e->kve_end; int prot = e->kve_protection; char path[64] = "";
        if (room > offsetof(struct kinfo_vmentry, kve_path)) { size_t n = room - offsetof(struct kinfo_vmentry, kve_path); if (n > sizeof path - 1) n = sizeof path - 1; memcpy(path, e->kve_path, n); path[n] = 0; }
        o += room;
        if (s < LO || z > HI || z <= s || shown++ > 220) continue;
        uint64_t last = 0; uint8_t t[16] = {0}; int bad = 0;   // the last byte that is not 0, in the last 64 KB
        for (uint64_t a = z; a > s && z - a < 0x10000 && !last; ) {
            a -= 0x1000; if (a < s) break;
            if (mdbg_copyout(pid, (intptr_t)a, pg, sizeof pg)) { bad++; continue; }
            for (int i = 0xfff; i >= 0; i--) if (pg[i]) { last = a + (uint64_t)i + 1; break; }
        }
        if (last >= s + 16 && mdbg_copyout(pid, (intptr_t)(last - 16), t, 16)) bad++;
        P("%09lx-%09lx p%x free %5lx%s", (long)s, (long)z, prot, (long)(last ? z - last : 0), last ? " tail " : bad ? " unread" : " zero");
        if (last) for (int i = 0; i < 16; i++) P("%02x", t[i]);
        P(" %s\n", path);
    }
    free(b); P("== end\n"); if (g) fclose(g);
    return 0;
}
