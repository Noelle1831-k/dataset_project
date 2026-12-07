#include "app.h"

void push_history(State *st) {
  Snapshot snap;
  snap.turn = st->turn;
  snap.gold = st->gold;
  snap.food = st->food;
  snap.faith = st->faith;
  snap.famine = st->famine;
  snap.next_id = st->next_id;
  snap.count = st->count;
  int i = 0;
  while (i < st->count) {
    snap.items[i] = st->items[i];
    i += 1;
  }
  if (st->hist_count >= HISTORY_LIMIT) {
    int j = 1;
    while (j < HISTORY_LIMIT) {
      st->history[j - 1] = st->history[j];
      j += 1;
    }
    st->hist_count = HISTORY_LIMIT - 1;
  }
  st->history[st->hist_count] = snap;
  st->hist_count = st->hist_count + 1;
}

void discard_last(State *st) {
  if (st->hist_count > 0) {
    st->hist_count = st->hist_count - 1;
  }
}

void undo_last(State *st, char *out) {
  if (st->hist_count == 0) {
    snprintf(out, MAX_OUT, "ERR EMPTY_HISTORY");
    return;
  }
  st->hist_count = st->hist_count - 1;
  Snapshot *snap = &st->history[st->hist_count];
  st->turn = snap->turn;
  st->gold = snap->gold;
  st->food = snap->food;
  st->faith = snap->faith;
  st->famine = snap->famine;
  st->next_id = snap->next_id;
  st->count = snap->count;
  int i = 0;
  while (i < snap->count) {
    st->items[i] = snap->items[i];
    i += 1;
  }
  snprintf(out, MAX_OUT, "OK UNDO");
}
