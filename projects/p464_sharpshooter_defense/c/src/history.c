#include "app.h"

void history_clear(History *history) {
  history->count = 0;
}

int history_depth(const History *history) {
  return history->count;
}

void history_push(History *history, const State *state) {
  if (history->count >= MAX_HISTORY) {
    for (int i = 1; i < history->count; i += 1) {
      history->frames[i - 1] = history->frames[i];
    }
    history->count -= 1;
  }
  state_clone(state, &history->frames[history->count]);
  history->count += 1;
}

bool history_rollback(History *history, State *state) {
  if (history->count <= 0) {
    return false;
  }
  history->count -= 1;
  state_clone(&history->frames[history->count], state);
  return true;
}
