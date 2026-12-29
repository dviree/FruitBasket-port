"""Puts the built probe.elf into probe.py: python3 gen.py probe.elf"""
import base64, sys, zlib
d = base64.b64encode(zlib.compress(open(sys.argv[1], 'rb').read(), 9)).decode()
open(__file__.replace('gen.py', 'probe.py'), 'w').write('''"""Sends probe.c's ELF to a PS5 (ELF loader, port 9021) while the game runs, and prints what it says. Only reads.
python3 probe.py <the PS5's address>"""
import base64, ftplib, socket, sys, time, zlib
ELF = zlib.decompress(base64.b64decode("""
%s
"""))
host = sys.argv[1]
s = socket.create_connection((host, 9021), timeout=10)
s.sendall(ELF)
s.shutdown(socket.SHUT_WR)
s.settimeout(20)
out = b''
try:
    while b'== end' not in out:
        c = s.recv(65536)
        if not c: break
        out += c
except OSError: pass
s.close()
if b'== end' not in out:  # the loader kept what it says: from its file
    time.sleep(3)
    got = []
    try:
        f = ftplib.FTP(); f.connect(host, 2121, timeout=10); f.login()
        f.retrlines('RETR /data/fruitbasket/probe.log', got.append); f.quit()
        out = '\\n'.join(got).encode()
    except Exception as e: print('no answer:', e)
print(out.decode('utf-8', 'replace'))
''' % '\n'.join(d[i:i + 120] for i in range(0, len(d), 120)))
