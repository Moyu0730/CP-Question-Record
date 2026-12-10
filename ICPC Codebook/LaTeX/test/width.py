"""List source lines wider than build.WIDTH ( they would wrap in the PDF )."""
import os, re, sys, glob
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import build
sys.stdout.reconfigure(encoding="utf-8")
root = os.path.join(os.path.dirname(build.__file__), 'src')
for f in sorted(glob.glob(os.path.join(root, '*', '*.*'))):
    ext = f.rsplit('.', 1)[1]
    if ext not in ('cpp', 'sh', 'mk'):
        continue
    tok = {'cpp': build.cpp_tokens, 'sh': build.sh_tokens, 'mk': build.mk_tokens}[ext]
    st = False
    for i, line in enumerate(open(f, encoding='utf-8').read().split('\n'), 1):
        t, st = tok(re.sub(r'@\{\w+\}', '5.12.3', line), st)
        n = build.vis_len(t)
        if n > build.WIDTH:
            print('%s:%d (%d) %s' % (os.path.relpath(f, root), i, n, line.strip()[:70]))
