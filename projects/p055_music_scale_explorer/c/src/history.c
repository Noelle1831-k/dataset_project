#include "app.h"

void history_init(History *history) {
  history->count = 0;
}

int history_push(History *history, const Record *record) {
  if (record->kind < 0) {
    return 0;
  }
  if (history->count >= HISTORY_CAPACITY) {
    int i = 0;
    while (i + 1 < HISTORY_CAPACITY) {
      history->records[i] = history->records[i + 1];
      i += 1;
    }
    history->count -= 1;
  }
  history->records[history->count] = *record;
  history->count += 1;
  return 1;
}

int history_pop(History *history, Record *out) {
  if (history->count == 0) {
    return 0;
  }
  *out = history->records[history->count - 1];
  history->count -= 1;
  return 1;
}

int history_undo(History *history, Store *store, int steps) {
  int applied = 0;
  while (applied < steps) {
    Record record;
    if (!history_pop(history, &record)) {
      break;
    }
    if (record.kind == 0) {
      Scale gone;
      store_remove(store, record.id, &gone);
    } else if (record.kind == 1) {
      if (record.has_snapshot) {
        store_restore(store, &record.snapshot);
      }
    } else if (record.kind == 2) {
      Scale *scale = store_get(store, record.id);
      if (scale != NULL) {
        int raw = scale->root - record.delta;
        scale->root = ((raw % 12) + 12) % 12;
        scale->rev += 1;
      }
    } else if (record.kind == 3) {
      Scale *scale = store_get(store, record.id);
      if (scale != NULL) {
        if (scale->plays > 0) {
          scale->plays -= 1;
        }
        scale->rev += 1;
      }
    }
    applied += 1;
  }
  return applied;
}
