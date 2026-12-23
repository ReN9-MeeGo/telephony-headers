#!/usr/bin/env python3
"""Compare the symbols test/symbols.o references with what the consumers import."""
import glob, subprocess, sys
tc, targets, obj = sys.argv[1:4]

def nm(*a):
    out = subprocess.run([tc + 'nm', *a], capture_output=True, text=True).stdout
    return {l.split()[-1] for l in out.splitlines() if l.strip()}

def find(pat):
    return [f for f in glob.glob(targets + '/*/usr/**/' + pat, recursive=True) if __import__('os').path.isfile(f)][0]

consumers = ['call-ui', 'call-history', 'libdialerui0.so.0.0.12', 'libcallui0.so.2.2011.08',
             'libstatusindicatormenu-call.so', 'celluid']
libs = ['libdialerui0.so.0.0.12', 'libcallui0.so.2.2011.08', 'libcontactswidgets.so.0.12.42',
        'libcontactsvoicemail.so.0.12.42', 'libmessagingif0.so.0.0.27', 'libcommhistory.so.0.0.1',
        'libemergencycaller.so.0.57.0-2+0m7']
und = set()
for c in consumers:
    und |= nm('-D', '-u', find(c))
have = nm('-u', obj)
bad = 0
for l in libs:
    exports = nm('-D', '--defined-only', find(l))
    need = und & exports
    miss = need - have
    print('%-34s needed %3d, declared %3d' % (l, len(need), len(need - miss)))
    for s in sorted(miss):
        print('   missing', subprocess.run(['c++filt', s], capture_output=True, text=True).stdout.strip())
    bad += len(miss)
sys.exit(bad != 0)
