// Time Complexity $O(\log C)$ per point
// Usage: int h = hilbert(l, r); // l, r < 2^pw
// Mo's order: sort queries by hilbert(l, r) instead of
//   (block, r), usually 1.5x ~ 2x faster
// Position of (x, y) on the Hilbert curve, adjacent
//   positions are adjacent cells
int hilbert( int x, int y, int pw = 21, int rot = 0 ){
  if( pw == 0 ) return 0;
  int h = 1LL << ( pw - 1 ), sub = 1LL << ( 2 * pw - 2 );
  int seg = x < h ? ( y < h ? 0 : 3 ) : ( y < h ? 1 : 2 );
  seg = ( seg + rot ) & 3;
  const int rd[4] = {3, 0, 0, 1};
  int nx = x & ( x ^ h ), ny = y & ( y ^ h );
  int add = hilbert(nx, ny, pw - 1, ( rot + rd[seg] ) & 3);
  if( seg == 0 || seg == 3 ) add = sub - add - 1;
  return seg * sub + add;
}
