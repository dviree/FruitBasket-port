#!/usr/bin/env python3
"""viree_ensure (sdk/runtime/host.c): the VIREE VI apps built into phoned, on a fake /data/fruitbasket.
Fresh: all five go in, whole. Again: nothing is written. Removed by the user: stays out. An older one: replaced and handed
over. A newer one: left alone. A half one (no app.json): put right.
Run from the repo root: python3 tests/viree_ensure_test.py (clang)"""
import shutil, subprocess, tempfile
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]; RT = ROOT / 'sdk/runtime'
host = (RT / 'host.c').read_text(); fbu = (RT / 'fbutil.h').read_text()
def cut(src, a, b): i = src.index(a); return src[i:src.index(b, i)]
helpers = cut(fbu, 'static int fb_vercmp(', "// the console's boot time") + cut(fbu, 'static int fb_put(', '// A payload already running')
code = cut(host, 'static void sha_hex(', '\n') + '\n' + cut(host, '// The VIREE VI apps (apps/viree), built', '// First run of a new version:')
S = ('car', 'race', 'patches', 'weather', 'radio')
E = {s: b'\x7fELF' + s.encode() * 9 for s in S}
J = b'{\n "version": "1.2.0"\n}\n'
def blob(n, b): return '#define %s_SIZE %d\nstatic const uint8_t %s[%d] = {%s};\n' % (n, len(b), n, len(b) + 1, ','.join(map(str, b + b'\0')))
with tempfile.TemporaryDirectory() as t:
    t = Path(t); (t / 'apps').mkdir(); (t / 'phoned').mkdir()
    (t / 't.c').write_text('#include <stdint.h>\n#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include <unistd.h>\n#include <sys/stat.h>\n#include "sha256.h"\n'
        '#define PDIR "%s/phoned"\n#define FB_APPS "%s/apps"\n#define L(...) (printf(__VA_ARGS__), printf("\\n"))\n' % (t, t) + helpers
        + ''.join(blob('VI_%s_ELF' % s.upper(), E[s]) + blob('VI_%s_JSON' % s.upper(), J) + blob('VI_%s_ICON' % s.upper(), b'icon') for s in S)
        + code + '\nint main(void) { viree_ensure(); return 0; }\n')
    subprocess.run(['clang', '-std=gnu11', '-O1', '-Wall', '-Werror', '-Wno-unused-function', '-I' + str(RT), '-o', t / 't', t / 't.c'], check=True)
    run = lambda: subprocess.run([t / 't'], check=True, capture_output=True, text=True).stdout
    A = lambda s: t / 'apps' / ('vi_' + s)
    whole = lambda s: (A(s) / 'app.elf').read_bytes() == E[s] and (A(s) / 'app.json').read_bytes() == J and (A(s) / 'icon.bc7').read_bytes() == b'icon'
    log = run(); assert log.count('installed') == 5 and all(map(whole, S)) and not (A('car') / 'start').exists(), log
    assert run() == '', 'a second start writes nothing'
    shutil.rmtree(A('race')); assert 'vi_race: removed, left out' in run() and not A('race').exists()
    run(); assert not A('race').exists(), 'still left out at the start after that'
    (A('car') / 'app.json').write_bytes(b'{\n "version": "1.1.9"\n}\n'); (A('car') / 'app.elf').write_bytes(b'\x7fELFold')
    log = run(); assert 'vi_car 1.1.9 -> 1.2.0: installed' in log and whole('car') and (A('car') / 'start').exists() and (A('car') / 'owner').read_text() == 'update', log
    (A('radio') / 'app.json').write_bytes(b'{\n "version": "1.3.0"\n}\n'); (A('radio') / 'app.elf').write_bytes(b'\x7fELFnew')
    assert 'vi_radio' not in run() and (A('radio') / 'app.elf').read_bytes() == b'\x7fELFnew'
    (t / 'phoned/vi_apps').write_text(''); assert 'vi_race missing -> 1.2.0: installed' in run() and whole('race')   # (the next version)
print('viree_ensure: ok')
