"""Outline of the Code Book.

Chapter : (title, options, items)      title '' = no chapter heading ( chapter 0 )
Leaf    : (key, title, 'dir/file')     .cpp C++  .mk Makefile  .sh shell  .tex LaTeX text
Group   : (key, title, [leaves])       a section with sub-sections
          (key, title, 'file', [leaves]) a section with its own code + sub-sections

Options : 'fixed'  keep the written order ( no reordering by the packer )
          'first'  the first item stays first
          'start'  first section number ( default 1 )

The packer ( build.py ) may reorder items inside a chapter and leaves inside a
group, to fill every column without splitting a block. Cross references in code
comments are written as @{key} and replaced by the final section number.
"""

BOOK = [
    ('', {}, [
        ('default', 'Default Code', '0-basic/default.cpp'),
        ('compile', 'Compile Command', [
            ('minmk', 'Min Makefile Template', '0-basic/minmk.mk'),
            ('makefile', 'Makefile Template', '0-basic/makefile.mk'),
            ('mkusage', 'Usage', '0-basic/usage.sh'),
            ('flags', 'Compile Flags', '0-basic/flags.sh'),
        ]),
        ('misc', 'Miscellaneous', [
            ('bitwise', 'Bitwise Table', '0-basic/bitwise.tex'),
            ('builtin', '__builtin', '0-basic/builtin.cpp'),
            ('fastio', 'Fast IO', '0-basic/fastio.cpp'),
            ('stack', 'Increase Stack Size', '0-basic/stack.cpp'),
        ]),
    ]),
    ('Data Structure', {}, [
        ('seg', 'Segment Tree', '1-ds/seg.cpp'),
        ('bitset', 'Bitset', '1-ds/bitset.cpp'),
        ('trie', 'Trie', '1-ds/trie.cpp'),
        ('dsu', 'Disjoint Set Union', '1-ds/dsu.cpp'),
        ('chash', 'Anti-hack Custom Hash', '1-ds/chash.cpp'),
        ('bit', 'Binary Indexed Tree', '1-ds/bit.cpp', [
            ('inversion', 'Inversion Count', '1-ds/inversion.cpp'),
        ]),
        ('sparse', 'Sparse Table', '1-ds/sparse.cpp'),
        ('treap', 'Treap', '1-ds/treap.cpp'),
        ('lichao', 'Li Chao Tree', '1-ds/lichao.cpp'),
        ('linecont', 'Line Container (Convex Hull Trick)', '1-ds/linecont.cpp'),
        ('mo', "Mo's Algorithm", '1-ds/mo.cpp', [
            ('motree', "Mo's on Tree", '1-ds/motree.cpp'),
            ('hilbert', 'Hilbert Order', '1-ds/hilbert.cpp'),
        ]),
        ('wavelet', 'Wavelet Matrix', '1-ds/wavelet.cpp'),
    ]),
    ('Graph Theory', {}, [
        ('sp', 'Shortest Path', [
            ('bellman', 'Bellman-Ford', '2-graph/bellman.cpp'),
            ('dijkstra', 'Dijkstra', '2-graph/dijkstra.cpp'),
            ('bfs01', '0-1 BFS', '2-graph/bfs01.cpp'),
            ('floyd', 'Floyd-Warshall', '2-graph/floyd.cpp'),
            ('ksp', 'K-th Shortest Path', '2-graph/ksp.cpp'),
            ('sptrick', 'Shortest Path Tricks', '2-graph/f_sptrick.tex'),
        ]),
        ('cc', 'Connected Component', [
            ('scc', 'Tarjan SCC', '2-graph/scc.cpp'),
            ('bcc', 'BCC, Cut Vertex & Bridge', '2-graph/bcc.cpp'),
            ('twosat', '2-SAT', '2-graph/twosat.cpp'),
        ]),
        ('topo', 'Topological Sort', '2-graph/topo.cpp'),
        ('hld', 'Heavy-Light Decomposition', '2-graph/hld.cpp'),
        ('eulerpath', 'Euler Path / Circuit', '2-graph/euler.cpp'),
        ('graphthm', 'Graph Theorems', '2-graph/f_graph.tex'),
    ]),
    ('Flow & Matching', {}, [
        ('dinic', 'Dinic', '3-flow/dinic.cpp'),
        ('mcmf', 'Min Cost Max Flow', '3-flow/mcmf.cpp'),
        ('bimatch', 'Bipartite Matching (Hopcroft-Karp)', '3-flow/bimatch.cpp'),
        ('km', 'Weighted Bipartite Matching (KM)', '3-flow/km.cpp'),
        ('genmatch', 'General Matching (Blossom)', '3-flow/genmatch.cpp'),
        ('flowmodel', 'Flow Models', '3-flow/flowmodel.tex'),
    ]),
    ('Tree', {}, [
        ('diameter', 'Tree Diameter', '4-tree/diameter.cpp'),
        ('flatten', 'Tree Flatten', '4-tree/flatten.cpp'),
        ('kruskal', 'Minimum Spanning Tree (Kruskal)', '4-tree/kruskal.cpp'),
        ('manhattan', 'Manhattan MST', '4-tree/manhattan.cpp'),
        ('lca', 'Lowest Common Ancestor', '4-tree/lca.cpp'),
        ('centroid', 'Centroid Decomposition', '4-tree/centroid.cpp'),
        ('virtualtree', 'Virtual Tree', '4-tree/virtualtree.cpp'),
        ('lct', 'Link-Cut Tree', '4-tree/lct.cpp'),
    ]),
    ('Math', {}, [
        ('exgcd', 'Extended GCD', '5-math/exgcd.cpp'),
        ('sieve', 'Linear Sieve', '5-math/sieve.cpp'),
        ('modstruct', 'Mod Struct', '5-math/modstruct.cpp'),
        ('crt', 'Chinese Remainder Theorem', '5-math/crt.cpp'),
        ('comb', 'Combination', '5-math/comb.cpp'),
        ('disc', 'Discretization', '5-math/disc.cpp'),
        ('phi', "Phi (Euler's Totient)", '5-math/phi.cpp'),
        ('binexp', 'Binary Exponentiation', [
            ('matmul', 'Matrix Multiplication', '5-math/matmul.cpp'),
            ('ksm', 'Digit Exponentiation', '5-math/ksm.cpp'),
            ('matexp', 'Matrix Exponentiation', '5-math/matexp.cpp'),
        ]),
        ('millerrabin', 'Miller-Rabin', '5-math/millerrabin.cpp'),
        ('pollard', "Pollard's Rho", '5-math/pollard.cpp'),
        ('conv', 'Convolution', [
            ('fft', 'FFT', '5-math/fft.cpp'),
            ('ntt', 'NTT', '5-math/ntt.cpp'),
            ('fwt', 'FWT (XOR / AND / OR)', '5-math/fwt.cpp'),
            ('subconv', 'Subset Convolution', '5-math/subconv.cpp'),
            ('poly', 'Polynomial Inv / Ln / Exp', '5-math/poly.cpp'),
        ]),
        ('gauss', 'Gaussian Elimination', '5-math/gauss.cpp'),
        ('det', 'Determinant & Inverse (mod p)', '5-math/det.cpp'),
        ('bsgs', 'Baby-Step Giant-Step', '5-math/bsgs.cpp'),
        ('sqrtmod', 'Modular Square Root', '5-math/sqrtmod.cpp'),
        ('bm', 'Berlekamp-Massey', '5-math/bm.cpp'),
        ('lagrange', 'Lagrange Interpolation', '5-math/lagrange.cpp'),
        ('formula', 'Some Mathematical Formula', [
            ('euler', "Euler's Theorem", '5-math/f_euler.tex'),
            ('fermat', "Fermat's Little Theorem", '5-math/f_fermat.tex'),
            ('geomseq', 'Geometric Sequence Formula', '5-math/f_geomseq.tex'),
            ('catalan', 'Catalan Number', '5-math/f_catalan.tex'),
            ('exgcdgen', 'Extended GCD General Formula', '5-math/f_exgcd.tex'),
            ('binom', 'Binomial Theorem', '5-math/f_binom.tex'),
            ('lucas', 'Lucas & Wilson Theorem', '5-math/f_lucas.tex'),
            ('mobius', 'Mobius Inversion & Divisors', '5-math/f_mobius.tex'),
            ('stirling', 'Stirling, Bell & Derangement', '5-math/f_stirling.tex'),
            ('burnside', 'Burnside & Polya', '5-math/f_burnside.tex'),
        ]),
    ]),
    ('Geometry', {}, [
        ('point', '2D Point', '6-geometry/point.cpp'),
        ('polar', 'Polar Angle Sort', '6-geometry/polar.cpp'),
        ('hull', 'Convex Hull', '6-geometry/hull.cpp'),
        ('convex', 'Point in Convex & Minkowski Sum', '6-geometry/convex.cpp'),
        ('trigf', 'Trigonometric Formula', [
            ('cosines', 'Law of Cosines', '6-geometry/f_cosines.tex'),
            ('sines', 'Law of Sines', '6-geometry/f_sines.tex'),
            ('trigfunc', 'Trigonometric Functions', '6-geometry/f_trig.tex'),
        ]),
        ('trig', 'Trigonometry', '6-geometry/trig.cpp'),
        ('segline', 'Line & Segment', '6-geometry/segline.cpp'),
        ('pick', 'Polygon Area & Pick', '6-geometry/f_pick.tex'),
        ('halfplane', 'Half-Plane Intersection', '6-geometry/halfplane.cpp'),
        ('closest', 'Closest Pair', '6-geometry/closest.cpp'),
        ('mec', 'Minimum Enclosing Circle', '6-geometry/mec.cpp'),
        ('circle', 'Circle Intersection & Tangent', '6-geometry/circle.cpp'),
        ('calipers', 'Rotating Calipers', '6-geometry/calipers.cpp'),
    ]),
    ('Dynamic Programming', {}, [
        ('knapsack', 'Knapsack', [
            ('knap01', '0/1 Knapsack', '7-dp/knap01.cpp'),
            ('knapunb', 'Unbounded Knapsack', '7-dp/knapunb.cpp'),
            ('knapbnd', 'Bounded Knapsack', '7-dp/knapbnd.cpp'),
        ]),
        ('lis', 'Longest Increasing Subsequence', '7-dp/lis.cpp'),
        ('lcs', 'Longest Common Subsequence', '7-dp/lcs.cpp'),
        ('aliens', 'Aliens Trick (WQS Binary Search)', '7-dp/aliens.cpp'),
        ('dpopt', 'DP Optimizations', '7-dp/f_dpopt.tex'),
    ]),
    ('String', {}, [
        ('kmp', 'KMP', '8-string/kmp.cpp'),
        ('rhash', 'Rolling Hash', '8-string/rhash.cpp'),
        ('zfunc', 'Z Function', '8-string/zfunc.cpp'),
        ('manacher', 'Manacher', '8-string/manacher.cpp'),
        ('minrot', 'Minimum Rotation', '8-string/minrot.cpp'),
        ('sa', 'Suffix Array & LCP', '8-string/sa.cpp'),
        ('aho', 'Aho-Corasick', '8-string/aho.cpp'),
        ('pam', 'Palindromic Tree', '8-string/pam.cpp'),
        ('sam', 'Suffix Automaton', '8-string/sam.cpp'),
    ]),
    ('How to Debug', {'fixed': True, 'start': 0}, [
        ('presubmit', 'Pre-submit', '10-debug/presubmit.tex'),
        ('general', 'General Debugging', '10-debug/general.tex'),
        ('wa', 'Wrong Answer', '10-debug/wa.tex'),
        ('tle', 'Time Limit Exceeded', '10-debug/tle.tex'),
        ('re', 'Runtime Error', '10-debug/re.tex'),
    ]),
]

# shorter titles for the 4-column table of contents ( headings keep the full title )
# key : the key it always directly follows ( the packer moves them together )
STICK = {'makefile': 'minmk', 'mkusage': 'makefile'}

TOC_SHORT = {
    'linecont': 'Line Container (CHT)',
    'bimatch': 'Hopcroft-Karp Matching',
    'km': 'KM Weighted Matching',
    'mincut': 'Stoer-Wagner Min Cut',
    'kruskal': 'MST (Kruskal)',
    'geomseq': 'Geometric Sequence',
    'exgcdgen': 'Ext GCD All Solutions',
    'mobius': 'Mobius & Divisors',
    'stirling': 'Stirling & Bell',
    'lis': 'Longest Increasing Subseq',
    'aliens': 'Aliens Trick (WQS)',
    'det': 'Determinant (mod p)',
    'circle': 'Circle Intersection',
    'convex': 'In Convex & Minkowski',
}
