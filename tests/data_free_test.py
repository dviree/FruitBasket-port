#!/usr/bin/env python3
"""host.c's data_free: the control block's place is refused when the module's own code names it. Run from the repo root."""
import os, re, subprocess, sys
src = open('sdk/runtime/host.c').read()
a = src.index('#define MOD_LO'); body = src[a:src.index('static int ctl_reset', a)]
ctl = re.search(r'CTL_VA\s+equ (0x[0-9a-f]+)', open('sdk/runtime/ctl.inc').read()).group(1)
end = re.search(r'#define CP_END (\S+)', src).group(1)
c = r'''#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#define CTL %sull
#define CP_END %s
#define L(...) (printf(__VA_ARGS__), putchar('\n'))
static pid_t g_pid = 1; static double phone_now(void) { return 0; }
static uint8_t text[0x500000]; static int g_unread;
static int dr_pixels(uint64_t a, void *b, size_t n) { if (g_unread) return -1; memcpy(b, text + (a - 0x801ac000ull), n); return 0; }
%s
static void lea(uint64_t at, uint64_t to) { uint8_t i[7] = {0x48, 0x8d, 0x05}; int32_t d = (int32_t)(to - (at + 7)); memcpy(i + 3, &d, 4); memcpy(text + (at - MOD_LO), i, 7); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %%d: %%s\n", __LINE__, #c); return 1; } } while (0)
int main(void) {
    memset(text, 0x90, sizeof text);
    g_unread = 1; CHECK(data_free() == -1); g_unread = 0;          // asked again, not kept
    lea(MOD_LO + 0x100, 0x80790108); CHECK(data_free() == 1);      // its own data, below the block
    lea(MOD_LO + 0x20000, CTL + 0x10); CHECK(data_free() == 1);    // once per game
    g_pid = 2; CHECK(data_free() == 0);
    memset(text + 0x20000, 0x90, 7); g_pid = 3; CHECK(data_free() == 1);
    for (int o = -7; o <= 0; o++) { lea(MOD_LO + 0x30000 + o, CTL + 0x1c00); g_pid++; CHECK(data_free() == 0); memset(text + 0x30000 + o, 0x90, 7); }   // across the pieces' border
    lea(CP_END - 7, CTL); g_pid++; CHECK(data_free() == 0); memset(text + (CP_END - 7 - MOD_LO), 0x90, 7);
    lea(MOD_LO + 0x100, MOD_DATA_END); g_pid++; CHECK(data_free() == 1);   // past the page: somebody else's
    puts("data_free: ok"); return 0;
}
''' % (ctl, end, body)
os.makedirs('tests/build', exist_ok=True); open('tests/build/data_free_test.c', 'w').write(c)
subprocess.check_call(['cc', '-O1', '-Wall', '-o', 'tests/build/data_free_test', 'tests/build/data_free_test.c'])
sys.exit(subprocess.call(['tests/build/data_free_test']))
