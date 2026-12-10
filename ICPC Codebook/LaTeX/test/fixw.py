"""apply exact line replacements : python test/fixw.py < pairs  ( file|||old|||new per block, ==== separated )"""
import sys, os
root = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'src')
sys.stdin.reconfigure(encoding="utf-8")
data = sys.stdin.read().split('\n====\n')
bad = 0
for blk in data:
    if not blk.strip():
        continue
    f, old, new = blk.split('|||')
    p = os.path.join(root, f.strip())
    s = open(p, encoding='utf-8').read()
    old = old.strip('\n'); new = new.strip('\n')
    if s.count(old) != 1:
        print('NOT UNIQUE/FOUND', f, repr(old[:50]), s.count(old)); bad += 1; continue
    s = s.replace(old, new)
    open(p, 'w', encoding='utf-8', newline='\n').write(s)
print('done, problems', bad)
