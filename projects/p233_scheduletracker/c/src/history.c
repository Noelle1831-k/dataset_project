#include "app.h"

void history_init(History *history) {
  history->count = 0;
}

int history_depth(const History *history) {
  return history->count;
}

void history_record(History *history, const char *kind, const Task *task) {
  if (history->count >= MAX_HISTORY) {
    int move = 1;
    while (move < history->count) {
      history->items[move - 1] = history->items[move];
      move += 1;
    }
    history->count -= 1;
  }
  HistoryEntry *entry = &history->items[history->count];
  snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
  entry->task = *task;
  history->count += 1;
}

int history_undo(History *history, Store *store, long long count) {
  int applied = 0;
  long long remaining = count;
  while (remaining > 0 && history->count > 0) {
    HistoryEntry entry = history->items[history->count - 1];
    history->count -= 1;
    if (strcmp(entry.kind, "del") == 0) {
      store_remove(store, entry.task.id);
    } else {
      if (store_find(store, entry.task.id) != NULL) {
        store_remove(store, entry.task.id);
      }
      store_add(store, &entry.task);
    }
    applied += 1;
    remaining -= 1;
  }
  return applied;
}

int undo_count(char **args, int argc, long long *value) {
  if (argc == 0) {
    *value = 1;
    return 1;
  }
  if (argc != 1) {
    set_error("E_ARG");
    return 0;
  }
  const char *text = args[0];
  size_t pos = 0;
  size_t length = strlen(text);
  if (length > 0 && (text[0] == '+' || text[0] == '-')) {
    pos = 1;
  }
  if (pos >= length) {
    set_error("E_ARG");
    return 0;
  }
  while (pos < length) {
    char ch = text[pos];
    if (ch < '0' || ch > '9') {
      set_error("E_ARG");
      return 0;
    }
    pos += 1;
  }
  int ok = 0;
  long long parsed = parse_integer(text, &ok);
  if (!ok || parsed < 1) {
    set_error("E_ARG");
    return 0;
  }
  *value = parsed;
  return 1;
}
