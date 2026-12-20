#include "../HelmetInterlock/Interlock.h"
#include <assert.h>
#include <stdio.h>

using G = Interlock;

void cycle(uint32_t t, bool interrupt) {
  G g;
  assert(g.update(t, false, false) == G::CHECK_OPEN);
  assert(g.update(t+299, false, false) == G::CHECK_OPEN);
  assert(g.update(t+300, false, false) == G::WAITING);
  assert(g.update(t+301, true, false) == G::WAITING);
  assert(g.update(t+4000, false, true) == G::WAITING);
  assert(g.update(t+4100, true, true) == G::VERIFYING);
  assert(g.update(t+5599, false, true) == G::WAITING);
  assert(g.update(t+5600, true, true) == G::VERIFYING);
  assert(g.update(t+7099, true, true) == G::VERIFYING);
  assert(g.update(t+7100, true, true) == G::PULSING);
  assert(g.update(t+7449, true, true) == G::PULSING);
  const auto terminal = interrupt ? G::INTERRUPTED : G::DONE;
  assert(g.update(t+7450, true, !interrupt) == terminal);
  assert(g.update(t+9000, false, false) == terminal);
  assert(g.update(t+12000, true, true) == terminal);
  assert(g.update(t+15000, true, true) == terminal);
}

int main() {
  G g;
  assert(g.update(0,true,true) == G::CHECK_OPEN);
  assert(g.update(5000,true,true) == G::CHECK_OPEN);
  assert(g.update(5100,false,false) == G::CHECK_OPEN);
  assert(g.update(5300,true,false) == G::CHECK_OPEN);
  assert(g.update(5500,false,false) == G::CHECK_OPEN);
  assert(g.update(5800,false,false) == G::WAITING);
  assert(g.update(6000,true,true) == G::VERIFYING);
  assert(g.update(7500,true,true) == G::PULSING);
  assert(g.update(7501,false,true) == G::INTERRUPTED);
  cycle(0,false);
  cycle(UINT32_MAX-6000,false);
  cycle(UINT32_MAX-7200,true);
  puts("All interlock tests passed");
}
