// Time Complexity $O(\text{input size})$, ~5x faster than cin
// Usage : int n = rd(); wt(n); ...
//         flush_out(); ( at the end of main )
// rd() reads one signed integer, skips any other chars
// fread buffer : do NOT mix with cin / scanf / cout
// wt(x, end) appends x and end ( default '\n' ) to obuf
// LLONG_MIN can not be printed ( -x overflows )
static char ibuf[1 << 16], obuf[1 << 16];
int ilen = 0, ipos = 0, opos = 0;
inline int gc(){
  if( ipos == ilen ){
    ilen = fread(ibuf, 1, sizeof(ibuf), stdin), ipos = 0;
    if( ilen <= 0 ) return -1; // EOF
  }
  return ibuf[ipos++];
}
inline int rd(){
  int c = gc(), x = 0, neg = 0;
  while( c != '-' && !isdigit(c) && c != -1 ) c = gc();
  if( c == '-' ) neg = 1, c = gc();
  for( ; isdigit(c) ; c = gc() ) x = x * 10 + c - '0';
  return neg ? -x : x;
}
inline void flush_out(){
  fwrite(obuf, 1, opos, stdout), opos = 0;
}
inline void wt( int x, char end = '\n' ){
  if( opos > ( 1 << 16 ) - 25 ) flush_out();
  if( x < 0 ) obuf[opos++] = '-', x = -x;
  char s[20];
  int k = 0;
  do s[k++] = '0' + x % 10; while( x /= 10 );
  while( k ) obuf[opos++] = s[--k];
  obuf[opos++] = end;
}
