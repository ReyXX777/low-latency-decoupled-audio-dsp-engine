#include "rt_ipc/SpscRing.h"
#include <cassert>
int main(){
  using namespace rae; SpscRing<int> r(4); assert(r.push(1)); assert(r.push(2));
  int v=0; assert(r.pop(v) && v==1); assert(r.pop(v) && v==2); assert(!r.pop(v));
  return 0;
}
