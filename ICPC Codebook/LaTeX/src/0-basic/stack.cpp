// Usage : move the body of main() into big_main(),
//         main() only starts a thread with a 512 MB stack
// Why : judge stack may be 8 MB, recursive dfs on a path
//   of 1e6 nodes crashes ( RE / SIGSEGV )
// Local test : ulimit -s unlimited ( see @{makefile} )
// Windows g++ : -Wl,--stack,536870912 instead
// Link error : add -pthread to the compile command
// Stack memory is counted only when it is used
#include<pthread.h>
void *big_main( void * ){
  // solve() ...
  return nullptr;
}
signed main(){
  pthread_attr_t attr;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 1LL << 29);
  pthread_t th;
  pthread_create(&th, &attr, big_main, nullptr);
  pthread_join(th, nullptr);
}
