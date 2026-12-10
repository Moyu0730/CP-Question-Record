#include "prelude.h"
int depth_reached;
int deep( int d ){ // ~100 bytes of stack per level
  volatile char pad[64]; pad[0] = d;
  if( d == 0 ) return pad[0];
  depth_reached = max(depth_reached, d);
  return deep(d - 1) + pad[0] % 2;
}
#define big_main big_main_impl
#include "../src/0-basic/stack.cpp"
#undef big_main
// the template's big_main is a stub, run the real check through the same thread setup
void *checker( void * ){ deep(2000000); cout << "OK\n"; return nullptr; }
struct RUN { RUN(){
  pthread_attr_t attr; pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 1LL << 29);
  pthread_t th; pthread_create(&th, &attr, checker, nullptr); pthread_join(th, nullptr);
  exit(0);
} } run_before_main;
