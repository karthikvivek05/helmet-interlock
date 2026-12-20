// Simulated switch sequence sampled every 10 ms with the production controller.
#include "../HelmetInterlock/Interlock.h"
#include <cstdio>

int main() {
  Interlock gate;
  const char* names[] = {"CHECK_OPEN","WAITING","VERIFYING","PULSING","DONE","INTERRUPTED"};
  std::puts("ms,head,buckle,state,D8");
  for (unsigned ms = 0; ms <= 11000; ms += 10) {
    bool head = ms >= 2400 && ms < 9000;
    bool buckle = (ms >= 1000 && ms < 2400) ||
                  (ms >= 3800 && ms < 4700) ||
                  (ms >= 5600 && ms < 9000);
    auto state = gate.update(ms, head, buckle);
    std::printf("%u,%d,%d,%s,%d\n",ms,head,buckle,names[state],state == Interlock::PULSING);
  }
}
