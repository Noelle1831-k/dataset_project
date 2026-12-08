#include "common.hpp"

using namespace std;
using namespace engine;

Timer engine::dom_create(const string &ident, const string &phase, i64 turns,
                         i64 budget, i64 alert) {
  Timer timer;
  timer.ident = ident;
  timer.phase = phase;
  timer.turns = turns;
  timer.budget = budget;
  timer.alert = alert;
  timer.used = 0;
  timer.elapsed = 0;
  timer.alerts = 0;
  timer.flagged = false;
  timer.status = kActive;
  timer.total_turns = turns;
  return timer;
}

i64 engine::dom_remaining(const Timer &timer) {
  i64 left = timer.budget - timer.used;
  return left > 0 ? left : 0;
}

bool engine::dom_hold(Timer &timer) {
  if (timer.status != kActive) {
    return false;
  }
  timer.status = kPaused;
  return true;
}

bool engine::dom_resume(Timer &timer) {
  if (timer.status != kPaused) {
    return false;
  }
  timer.status = kActive;
  return true;
}

bool engine::dom_end_turn(Timer &timer) {
  if (timer.status == kFinished || timer.turns <= 0) {
    return false;
  }
  timer.turns -= 1;
  timer.used = 0;
  timer.flagged = false;
  if (timer.turns == 0) {
    timer.status = kFinished;
  }
  return true;
}

bool engine::dom_consume(Timer &timer, i64 seconds, i64 &ended, bool &alerted) {
  if (timer.status != kActive) {
    return false;
  }
  timer.used += seconds;
  timer.elapsed += seconds;
  ended = 0;
  while (timer.used >= timer.budget && timer.turns > 0) {
    timer.used -= timer.budget;
    timer.turns -= 1;
    timer.flagged = false;
    ended += 1;
    if (timer.turns == 0) {
      timer.status = kFinished;
      timer.used = 0;
      break;
    }
  }
  alerted = false;
  if (timer.status == kActive && !timer.flagged &&
      dom_remaining(timer) <= timer.alert) {
    timer.flagged = true;
    timer.alerts += 1;
    alerted = true;
  }
  return true;
}
