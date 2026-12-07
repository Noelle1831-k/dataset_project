#include "app.h"

void history_push(History *history, const char *op, const Room *snap, int previous) {
  if (history->count >= MAX_HISTORY) {
    memmove(&history->entries[0], &history->entries[1], sizeof(Entry) * (size_t)(MAX_HISTORY - 1));
    history->count = MAX_HISTORY - 1;
  }
  Entry *slot = &history->entries[history->count];
  snprintf(slot->op, sizeof(slot->op), "%s", op);
  slot->room = *snap;
  slot->previous = previous;
  history->count += 1;
}

bool history_pop(History *history, Entry *out) {
  if (history->count <= 0) {
    return false;
  }
  history->count -= 1;
  *out = history->entries[history->count];
  return true;
}

void undo_command(History *history, Store *store) {
  if (history->count == 0) {
    printf("%s\n", ERR_EMPTY);
    return;
  }
  Entry entry;
  if (!history_pop(history, &entry)) {
    printf("%s\n", ERR_EMPTY);
    return;
  }
  if (strcmp(entry.op, "add") == 0) {
    store_drop(store, entry.room.id);
    printf("OK UNDO %s\n", entry.room.id);
    return;
  }
  if (strcmp(entry.op, "occ") == 0) {
    Room *room = store_get(store, entry.room.id);
    if (room == NULL) {
      printf("%s\n", ERR_EMPTY);
      return;
    }
    room->occupancy = entry.previous;
    printf("OK UNDO %s\n", entry.room.id);
    return;
  }
  if (strcmp(entry.op, "del") == 0) {
    store_restore(store, &entry.room);
    printf("OK UNDO %s\n", entry.room.id);
    return;
  }
  printf("%s\n", ERR_EMPTY);
}
