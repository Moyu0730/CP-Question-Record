"""Build the Code Book PDF ( XeLaTeX ).

  python build.py 10             build ../2026 Code Book v10.pdf
  python build.py 10 --no-pack   keep the order written in book.py
  python build.py --dry          build only build/main.pdf

Steps
  1. render every source file in src/ to LaTeX ( syntax colors, line numbers )
  2. measure every block with XeLaTeX
  3. pack : reorder sections inside each chapter so that no block is split
     across columns and the fewest columns are used ( simulated annealing )
  4. write content.tex, compile main.tex, fill the scratch grid so the PDF
     has exactly PAGES pages, verify block positions, copy the PDF
"""
import os, re, sys, json, random, math, shutil, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from book import BOOK, TOC_SHORT

PAGES = 25                        # ICPC limit, the grid fills up to here
WIDTH = 66                        # code characters per line ( 7pt Consolas, 67 fit )
GAP = 5.0                         # \cbgap
HEAD = {1: 20.0, 2: 15.0, 3: 12.5}   # fixed heading heights ( codebook.sty )
LEAD = 8.0                        # \cblead
XELATEX = shutil.which('xelatex') or os.path.expandvars(
    r'%LOCALAPPDATA%\Programs\MiKTeX\miktex\bin\x64\xelatex.exe')
BUILD = os.path.join(HERE, 'build')

# ================================================================
#  outline
# ================================================================


def load_book():
    chapters = []
    for ci, (title, opts, items) in enumerate(BOOK):
        nodes = []
        for it in items:
            if isinstance(it[2], list):
                n = {'key': it[0], 'title': it[1], 'file': None, 'children': it[2]}
            elif len(it) == 4:
                n = {'key': it[0], 'title': it[1], 'file': it[2], 'children': it[3]}
            else:
                n = {'key': it[0], 'title': it[1], 'file': it[2], 'children': []}
            n['children'] = [{'key': c[0], 'title': c[1], 'file': c[2], 'children': []}
                             for c in n['children']]
            nodes.append(n)
        chapters.append({'num': ci, 'title': title, 'opts': opts, 'items': nodes,
                         'key': 'ch%d' % ci})
    keys = [n['key'] for ch in chapters for n in ch['items']] + \
           [c['key'] for ch in chapters for n in ch['items'] for c in n['children']]
    dup = sorted({k for k in keys if keys.count(k) > 1})
    if dup:
        sys.exit('duplicate keys in book.py : %s' % ', '.join(dup))
    return chapters


def default_order(chapters):
    return {'items': [[n['key'] for n in ch['items']] for ch in chapters],
            'children': {n['key']: [c['key'] for c in n['children']]
                         for ch in chapters for n in ch['items'] if n['children']}}


def walk(chapters, order):
    """yield ( level, number, node ) in document order"""
    nodes = {n['key']: n for ch in chapters for n in ch['items']}
    kids = {c['key']: c for ch in chapters for n in ch['items'] for c in n['children']}
    for ci, ch in enumerate(chapters):
        if ch['title']:
            yield 1, str(ch['num']), {'key': ch['key'], 'title': ch['title'], 'file': None}
        start = ch['opts'].get('start', 1)
        for si, k in enumerate(order['items'][ci]):
            num = '%d.%d' % (ch['num'], start + si)
            yield 2, num, nodes[k]
            for ki, c in enumerate(order['children'].get(k, [])):
                yield 3, '%s.%d' % (num, ki + 1), kids[c]


def numbering(chapters, order):
    return {n['key']: num for lvl, num, n in walk(chapters, order)}


def chains(chapters, order):
    """blocks in document order : ( [ heading levels... ], content key, [ heading nodes ] )
    headings with no content of their own are glued to the next block"""
    out, pend = [], []
    for lvl, num, n in walk(chapters, order):
        pend.append((lvl, num, n))
        if n['file']:
            out.append(pend)
            pend = []
    return out

# ================================================================
#  syntax highlighting  ->  token lists [ ( class, text ) ]
# ================================================================


BOLD_KW = {'for', 'if', 'else', 'return', 'const', 'struct', 'while', 'do', 'template', 'true',
           'false', 'break', 'continue', 'static', 'using', 'namespace', 'inline', 'friend',
           'explicit', 'public', 'private', 'class', 'new', 'delete', 'this', 'switch', 'case',
           'default', 'typedef', 'constexpr', 'nullptr', 'sizeof', 'mutable', 'enum', 'union',
           'goto', 'decltype', 'virtual', 'throw', 'try', 'catch', 'noexcept'}
TYPE_KW = {'int', 'bool', 'void', 'auto', 'vector', 'string', 'char', 'bitset', 'signed',
           'unsigned', 'size_t', 'uint64_t', 'uint32_t', 'int64_t', 'double', 'float', 'short',
           '__int128'}
TOK = re.compile(r'''(?P<str>"(?:\\.|[^"\\])*"?)|(?P<chr>'(?:\\.|[^'\\])*'?)|'''
                 r'''(?P<op>operator\s*(?:\(\)|\[\]|[^\s(]+))|(?P<id>[A-Za-z_]\w*)|(?P<ws>\s+)|(?P<o>.)''')


def comment_tokens(t):
    out = []
    for p in re.split(r'(\$[^$]+\$)', t):
        if not p:
            continue
        out.append(('CM' if p.startswith('$') and p.endswith('$') and len(p) > 1 else 'C', p))
    return out


def cpp_tokens(line, state):
    """state : True while inside /* */"""
    out, i = [], 0
    if state:
        j = line.find('*/')
        if j < 0:
            return comment_tokens(line), True
        out += comment_tokens(line[:j + 2])
        i = j + 2
    m = re.match(r'(\s*)(#\s*\w+)(.*)$', line[i:]) if i == 0 else None
    if m:
        out.append(('', m.group(1)))
        out.append(('K', m.group(2)))
        rest = m.group(3)
        if m.group(2).replace(' ', '') == '#include':
            k = rest.find('//')
            out.append(('T', rest if k < 0 else rest[:k]))
            if k >= 0:
                out += comment_tokens(rest[k:])
            return out, False
        line, i = rest, 0
    while i < len(line):
        if line.startswith('//', i):
            out += comment_tokens(line[i:])
            return out, False
        if line.startswith('/*', i):
            j = line.find('*/', i + 2)
            if j < 0:
                out += comment_tokens(line[i:])
                return out, True
            out += comment_tokens(line[i:j + 2])
            i = j + 2
            continue
        m = TOK.match(line, i)
        g, t = m.lastgroup, m.group()
        if g in ('str', 'chr'):
            out.append(('T', t))
        elif g == 'op':
            out.append(('K', t))
        elif g == 'id':
            out.append(('K' if t in BOLD_KW else 'T' if t in TYPE_KW else '', t))
        else:
            out.append(('', t))
        i = m.end()
    return out, False


def mk_tokens(line, state):
    out = []
    if line.startswith('\t'):
        out.append(('', '    '))
        line = line[1:]
    if line.startswith('%'):
        out.append(('MP', '%'))
        line = line[1:]
    for t in re.findall(r'\$\$|\$@|\$<|^@|\\$|[^$@\\]+|.', line):
        if t in ('$$', '$@', '$<', '@'):
            out.append(('MV', t))
        elif t == '\\':
            out.append(('MG', t))
        else:
            out.append(('', t))
    return out, False


def sh_tokens(line, state):
    k = line.find('//')
    if k < 0:
        return [('', line)], False
    return [('', line[:k]), ('C', line[k:])], False


# ================================================================
#  tokens  ->  LaTeX
# ================================================================


ESC = {'\\': r'\textbackslash{}', '{': r'\{', '}': r'\}', '$': r'\$', '&': r'\&', '#': r'\#',
       '^': r'\textasciicircum{}', '_': r'\_', '%': r'\%', '~': r'\textasciitilde{}',
       ' ': r'\ ', '⮕': r'\arw{}', '\t': r'\ \ \ \ '}


def esc(t):
    return ''.join(ESC.get(c, c) for c in t)


def math_len(m):
    s = re.sub(r'\\(left|right|cdot|,|;|!)', ' ', m[1:-1])
    s = re.sub(r'\\[a-zA-Z]+', 'xx', s)
    return max(1, len(re.sub(r'[{}^_ ]', '', s)) + s.count(' ') // 2)


def vis_len(toks):
    return sum((math_len(t) if c == 'CM' else len(t)) + t.count('⮕') for c, t in toks)  # arrow is wider


def to_latex(toks):
    out = ''
    for c, t in toks:
        if not t:
            continue
        if c == 'CM':
            out += r'\C{' + t + '}'
            continue
        e = esc(t)
        out += {'': e, 'K': r'\K{%s}', 'T': r'\T{%s}', 'C': r'\C{%s}', 'MV': r'\MV{%s}',
                'MP': r'\MP{%s}', 'MG': r'\MG{%s}'}[c].replace('%s', e) if c else e
    return out


def split_tokens(toks, pos):
    """split a token list at visible position pos ( math is never split )"""
    a, b, n = [], [], 0
    for c, t in toks:
        L = math_len(t) if c == 'CM' else len(t)
        if n + L <= pos:
            a.append((c, t))
        elif n >= pos or c == 'CM':
            b.append((c, t))
        else:
            a.append((c, t[:pos - n]))
            b.append((c, t[pos - n:]))
        n += L
    return a, b


WARN = []


def render_code(path, lines, kind):
    tok = {'cpp': cpp_tokens, 'mk': mk_tokens, 'sh': sh_tokens}[kind]
    out, state = [], False
    for no, line in enumerate(lines, 1):
        toks, state = tok(line.rstrip('\n'), state)
        first = True
        while True:
            if vis_len(toks) <= WIDTH:
                part, toks = toks, []
            else:
                flat = ''.join('x' * math_len(t) if c == 'CM' else t for c, t in toks)
                cut = max([i + 1 for i, ch in enumerate(flat[:WIDTH]) if ch in ' ,'] or [WIDTH])
                part, toks = split_tokens(toks, cut)
                ind = 8 if line.lstrip().startswith('#') else len(line) - len(line.lstrip()) + 4
                toks = [('', ' ' * ind)] + [(c, t.lstrip() if i == 0 else t)
                                            for i, (c, t) in enumerate(toks)]
                WARN.append('wrapped %s:%d' % (path, no))
            tex = to_latex(part)
            out.append((r'\cl{%02d}{%s}' % (no, tex)) if first else (r'\cc{%s}' % tex))
            first = False
            if not toks:
                break
    return '\\begin{cbcode}\n' + '\n'.join(out) + '\n\\end{cbcode}'


def render_file(rel, nums):
    path = os.path.join(HERE, 'src', rel)
    text = open(path, encoding='utf-8').read()
    text = re.sub(r'@\{(\w+)\}', lambda m: nums.get(m.group(1), '??' + m.group(1)), text)
    ext = rel.rsplit('.', 1)[1]
    if ext == 'tex':
        return '\\begin{cbtext}\n' + text.strip() + '\n\\end{cbtext}'
    lines = text.rstrip('\n').split('\n')
    while lines and not lines[0].strip():
        lines.pop(0)
    return render_code(rel, lines, {'cpp': 'cpp', 'h': 'cpp', 'mk': 'mk', 'sh': 'sh'}[ext])


def head_tex(lvl, num, n):
    t = esc(n['title']).replace(r'\ ', ' ')
    return r'\cbhead{%d}{%s}{%s}{%s}' % (lvl, num, t, n['key'])

# ================================================================
#  XeLaTeX
# ================================================================


def xelatex(name, runs=1):
    for _ in range(runs):
        r = subprocess.run([XELATEX, '-interaction=nonstopmode', '-halt-on-error', name + '.tex'],
                           cwd=BUILD, capture_output=True, text=True, encoding='utf-8',
                           errors='replace')
        log = open(os.path.join(BUILD, name + '.log'), encoding='utf-8', errors='replace').read()
        if r.returncode != 0:
            err = log[log.find('\n!'):][:1500] if '\n!' in log else r.stdout[-1500:]
            sys.exit('XeLaTeX failed on %s.tex\n%s' % (name, err))
    return log


def toc_tex(chapters, order):
    ent = [(lvl, num, n) for lvl, num, n in walk(chapters, order)]
    rows = (len(ent) + 3) // 4
    cols = [ent[i * rows:(i + 1) * rows] for i in range(4)]
    body = []
    for col in cols:
        body.append(r'\toccol{%' + '\n' + '\n'.join(
            r'\tocl{%d}{%s}{%s}{%s}' % (lvl, num, esc(TOC_SHORT.get(n['key'], n['title'])).replace(r'\ ', ' '),
                                        n['key'])
            for lvl, num, n in col) + '}')
    return ('\\setlength\\tocw{\\dimexpr(\\textwidth-18pt)/4\\relax}%\n'
            '\\twocolumn[{\\hbox to\\textwidth{' + '\\hfill\n'.join(body) + '}'
            '\\vskip2pt\\hrule}]\n')


def measure(chapters, order, nums):
    """returns heights of every content block and the column capacities"""
    os.makedirs(BUILD, exist_ok=True)
    blocks = {}
    for lvl, num, n in walk(chapters, order):
        if n['file']:
            blocks[n['key']] = render_file(n['file'], nums)
    doc = ['\\documentclass[twocolumn]{article}', '\\usepackage{codebook}', '\\begin{document}',
           '\\makeatletter', toc_tex(chapters, order),
           '\\typeout{CBCAP \\the\\@colht}', '\\typeout{CBTH \\the\\textheight}']
    for k, b in blocks.items():
        doc.append('\\setbox0\\vbox{\\hsize\\columnwidth\\offinterlineskip\\cbbody{%s}}'
                   '\\typeout{CBM %s \\the\\ht0}' % (b, k))
    doc.append('\\end{document}')
    open(os.path.join(BUILD, 'measure.tex'), 'w', encoding='utf-8').write('\n'.join(doc))
    shutil.copy(os.path.join(HERE, 'codebook.sty'), BUILD)
    log = xelatex('measure')
    log = log.replace('\n', ' ')
    pt = lambda s: float(s.replace('pt', ''))
    H = {m.group(1): pt(m.group(2)) for m in re.finditer(r'CBM (\w+) ([\d.]+pt)', log)}
    cap1 = pt(re.search(r'CBCAP ([\d.]+pt)', log).group(1))
    th = pt(re.search(r'CBTH ([\d.]+pt)', log).group(1))
    wide = len(re.findall(r'CBWIDE', log))
    return H, cap1, th, blocks, wide

# ================================================================
#  packing
# ================================================================


def simulate(chapters, order, H, cap1, th):
    col, y, lay = 0, None, []
    for ch in chains(chapters, order):
        h = sum(HEAD[l] for l, _, _ in ch) + H[ch[-1][2]['key']]
        s = 0 if y is None else y + GAP
        cap = cap1 if col < 2 else th
        if s + h > cap - 0.1 and y is not None:
            col += 1
            s = 0
        y = s + h
        lay.append((col, s, h, ch))
    return col, y, lay


def score(chapters, order, H, cap1, th):
    """fewer columns first, then fuller columns ( sum of fill^2, classic bin packing guide )"""
    col, y, lay = simulate(chapters, order, H, cap1, th)
    used = [0.0] * (col + 1)
    for c, s, h, _ in lay:
        used[c] = max(used[c], s + h)
    return col * 1000 - 100 * sum((u / (cap1 if k < 2 else th)) ** 2 for k, u in enumerate(used))


def pack(chapters, H, cap1, th, seed=7):
    random.seed(seed)
    base = default_order(chapters)
    movable = [ci for ci, ch in enumerate(chapters)
               if not ch['opts'].get('fixed') and len(ch['items']) > 1 + bool(ch['opts'].get('first'))]
    groups = [n['key'] for ch in chapters if not ch['opts'].get('fixed')
              for n in ch['items'] if len(n['children']) > 1]

    def neighbour(o):
        o = json.loads(json.dumps(o))
        if groups and random.random() < 0.25:
            v = o['children'][random.choice(groups)]
            i, j = random.sample(range(len(v)), 2)
            v[i], v[j] = v[j], v[i]
            return o
        ci = random.choice(movable)
        gs = o['items'][ci]
        lo = 1 if chapters[ci]['opts'].get('first') else 0
        i, j = random.sample(range(lo, len(gs)), 2)
        if random.random() < 0.5:
            gs[i], gs[j] = gs[j], gs[i]
        else:
            gs.insert(j, gs.pop(i))
        return o

    f = lambda o: score(chapters, o, H, cap1, th)
    best, bestv = base, f(base)
    for restart in range(2):
        cur, curv = base, f(base)
        T = 50.0
        for it in range(100000):
            n = neighbour(cur)
            v = f(n)
            if v < curv or random.random() < math.exp((curv - v) / T):
                cur, curv = n, v
                if v < bestv:
                    best, bestv = n, v
            T = max(0.05, T * 0.9998)
    return best

# ================================================================
#  main
# ================================================================


def content_tex(chapters, order, nums, blocks, grid_cols):
    out = ['% generated by build.py, edit src/ and book.py instead', toc_tex(chapters, order)]
    for ch in chains(chapters, order):
        heads = ''.join(head_tex(l, num, n) for l, num, n in ch)
        key = ch[-1][2]['key']
        out.append('\\cbblock{%s}{%s%%\n\\cbbody{%s}}' % (key, heads, blocks[key]))
    out.append('\\cbgridrest')
    out += ['\\cbgridcol'] * grid_cols
    return '\n'.join(out) + '\n'


def verify(chapters, order):
    pos = {}
    for line in open(os.path.join(BUILD, 'main.cbpos'), encoding='utf-8'):
        tb, key, page, x, y = line.split()
        pos[(tb, key)] = (int(page), int(x) / 65536, int(y) / 65536)
    bad = []
    for ch in chains(chapters, order):
        k = ch[-1][2]['key']
        t, b = pos[('T', k)], pos[('B', k)]
        if t[0] != b[0] or abs(t[1] - b[1]) > 1 or b[2] < 13.5:
            bad.append(k)
    return pos, bad


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    version = args[0] if args else open(os.path.join(HERE, 'VERSION')).read().strip()
    chapters = load_book()
    order = default_order(chapters)
    order_file = os.path.join(HERE, 'order.json')
    nums = numbering(chapters, order)
    H, cap1, th, blocks, wide = measure(chapters, order, nums)
    print('measured %d blocks, page-1 column %.1fpt, column %.1fpt' % (len(H), cap1, th))
    for k, h in H.items():
        if h + HEAD[2] + HEAD[1] > th:
            print('  WARNING block taller than a column :', k, h)
    if '--no-pack' not in sys.argv:
        for it in range(3):
            order = pack(chapters, H, cap1, th)
            nums2 = numbering(chapters, order)
            H2, cap1, th, blocks, wide = measure(chapters, order, nums2)
            if H2 == H and nums2 == nums:
                break
            H, nums = H2, nums2
        nums = numbering(chapters, order)
    json.dump(order, open(order_file, 'w'), indent=1)
    col, y, lay = simulate(chapters, order, H, cap1, th)
    print('content uses %d columns ( %.1f pages ), last column %.0f%% full'
          % (col + 1, (col + 1) / 2, 100 * y / th))
    if col + 1 > 2 * PAGES:
        sys.exit('content does not fit in %d pages' % PAGES)
    for k in range(col + 1):
        items = [e for e in lay if e[0] == k]
        used = max(e[1] + e[2] for e in items)
        print('  col %2d %3.0f%% : %s' % (k + 1, 100 * used / (cap1 if k < 2 else th),
                                          ', '.join(e[3][-1][1] for e in items)))
    grid = 2 * PAGES - 1 - col
    for attempt in range(4):
        open(os.path.join(BUILD, 'content.tex'), 'w', encoding='utf-8').write(
            content_tex(chapters, order, nums, blocks, grid))
        shutil.copy(os.path.join(HERE, 'main.tex'), BUILD)
        shutil.copy(os.path.join(HERE, 'codebook.sty'), BUILD)
        log = xelatex('main', runs=2)
        if 'Rerun' in log:
            log = xelatex('main')
        pages = int(re.search(r'Output written on .*?\((\d+) page', log.replace('\n', ' ')).group(1))
        if pages == PAGES:
            break
        grid += 2 * (PAGES - pages)
        print('  pages %d, adjusting grid columns to %d' % (pages, grid))
    for w in re.findall(r'LaTeX Warning: (Label .*?multiply defined|Reference .*?undefined)', log):
        print('  LATEX WARNING :', w)
    pos, bad = verify(chapters, order)
    wide = len(re.findall(r'CBWIDE', log))
    print('pages %d, split / overflowing blocks %d, too wide lines %d' % (pages, len(bad), wide))
    for w in sorted(set(WARN)):
        print('  ' + w)
    if bad:
        print('  BAD :', bad)
    shutil.copy(os.path.join(BUILD, 'content.tex'), os.path.join(HERE, 'content.tex'))
    if '--dry' in sys.argv:
        print('-> build/main.pdf ( dry run )')
        return
    dst = os.path.join(os.path.dirname(HERE), '2026 Code Book v%s.pdf' % version)
    shutil.copy(os.path.join(BUILD, 'main.pdf'), dst)
    print('->', dst)


if __name__ == '__main__':
    main()
