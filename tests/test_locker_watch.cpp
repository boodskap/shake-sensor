// Plays made-up movements to the logic, one look a second.
#include "../firmware/shake_sensor/locker_watch.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

const uint32_t HOLD = 5 * 60000;

struct Player {
  LockerWatch watch;
  uint32_t now;
  bool heard = true;  // whether the reports arrive
  explicit Player(uint32_t t0) : now(t0) {
    watch.settle(now);
    still(61);
  }
  // One character for each second: x moved, anything else did not
  void play(const char* seconds) {
    for (; *seconds; seconds++) {
      now += 1000;
      watch.look(*seconds == 'x', now, HOLD);
      if (heard) watch.heard(watch.disturbed(), watch.times());
    }
  }
  void still(int seconds) {
    for (int i = 0; i < seconds; i++) play(".");
  }
};

void playAll(uint32_t t0) {
  {  // a neighbour's door: one bump, or one that falls into two looks
    Player p(t0);
    p.play("x");
    p.still(60);
    p.play("xx");
    p.still(60);
    CHECK(!p.watch.disturbed() && p.watch.times() == 0);
    for (int i = 0; i < 50; i++) p.play("x.....x........");  // now and then, but never three within ten seconds
    CHECK(p.watch.times() == 0);
  }
  {  // opened, searched and closed
    Player p(t0);
    p.play("x..x.");
    CHECK(!p.watch.disturbed());
    p.play("x");
    CHECK(p.watch.disturbed() && p.watch.times() == 1);
    p.still(299);
    CHECK(p.watch.disturbed());
    p.still(1);
    CHECK(!p.watch.disturbed());
    p.play("x");  // old movements do not count again
    CHECK(!p.watch.disturbed());
    p.still(20);
    p.play("xxx");
    CHECK(p.watch.disturbed() && p.watch.times() == 2);
  }
  {  // somebody works on it for long: one disturbance, which ends after the last movement
    Player p(t0);
    for (int i = 0; i < 200; i++) p.play("x....x...");
    CHECK(p.watch.disturbed() && p.watch.times() == 1);
    p.still(301);
    CHECK(!p.watch.disturbed());
  }
  {  // nobody hears it: the yes is kept until it has arrived
    Player p(t0);
    p.heard = false;
    p.play("xxx");
    p.still(7200);
    CHECK(p.watch.disturbed());
    p.heard = true;
    p.still(2);
    CHECK(!p.watch.disturbed() && p.watch.times() == 1);
  }
  {  // a late answer to an older report does not count for a new disturbance
    LockerWatch w;
    uint32_t now = t0;
    for (int i = 0; i < 3; i++) w.look(true, now += 1000, HOLD);
    w.heard(false, 0);
    w.look(false, now += HOLD, HOLD);
    CHECK(w.disturbed());
  }
  {  // being put in place, after power-up or charging, does not count
    LockerWatch w;
    uint32_t now = t0;
    w.settle(now);
    for (int i = 0; i < 59; i++) w.look(true, now += 1000, HOLD);
    CHECK(!w.disturbed());
    w.look(false, now += 1000, HOLD);
    w.look(true, now += 1000, HOLD);
    w.look(true, now += 1000, HOLD);
    CHECK(!w.disturbed());
    w.look(true, now += 1000, HOLD);
    CHECK(w.disturbed());
  }
}

int main() {
  playAll(1000);
  playAll(UINT32_MAX - 200000);  // the clock starts again at 0 after 49 days
  for (int s = 2; s <= 10; s++) CHECK(wakeSteps(s) < wakeSteps(s - 1));
  CHECK(wakeSteps(-5) == wakeSteps(1) && wakeSteps(99) == 1 && wakeSteps(1) <= 63);
  puts("Locker logic: all good");
}
