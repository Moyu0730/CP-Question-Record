"""Compile and run the template tests.

  python test/run.py            run every test/t_*.cpp
  python test/run.py seg dsu    run only t_seg.cpp, t_dsu.cpp

prelude.h = the memorized macros and constants the templates rely on ( not in
the book ), MAXN is lowered so many templates fit in memory together. Each test includes
prelude.h, then the src files it checks, compares with brute force on random
data and prints OK.
"""
import os, re, sys, glob, shutil, subprocess, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
GXX = 'C:/TDM-GCC-64/bin/g++.exe' if os.path.exists('C:/TDM-GCC-64/bin/g++.exe') else 'g++'
OUT = os.path.join(HERE, 'bin')


def main():
    os.makedirs(OUT, exist_ok=True)
    names = sys.argv[1:] or sorted(os.path.basename(f)[2:-4] for f in glob.glob(os.path.join(HERE, 't_*.cpp')))
    fails = []
    for n in names:
        src = os.path.join(HERE, 't_%s.cpp' % n)
        exe = os.path.join(OUT, n + '.exe')
        t0 = time.time()
        r = subprocess.run([GXX, '-std=c++17', '-O2', '-Wall', '-Wno-unused', '-Wl,--stack,268435456',
                            '-o', exe, src], capture_output=True, text=True)
        if r.returncode:
            fails.append(n)
            print('%-12s COMPILE ERROR\n%s' % (n, r.stderr[-3000:]))
            continue
        try:
            r = subprocess.run([exe], capture_output=True, text=True, timeout=120)
            out = (r.stdout + r.stderr).strip()
        except subprocess.TimeoutExpired:
            out = 'TIMEOUT'
        ok = r.returncode == 0 and out.endswith('OK')
        if not ok:
            fails.append(n)
        print('%-12s %s %5.1fs  %s' % (n, 'ok  ' if ok else 'FAIL', time.time() - t0, out[-300:]))
    print('%d tests, %d failed %s' % (len(names), len(fails), ' '.join(fails)))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
