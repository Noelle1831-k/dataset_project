#include "app.h"

void history_init(History *hist) {
  hist->count = 0;
}

void history_clear(History *hist) {
  for (int i = 0; i < hist->count; i++) {
    free(hist->entries[i].state);
    hist->entries[i].state = NULL;
  }
  hist->count = 0;
}

void push_snapshot(History *hist, const Store *state, const char *action) {
  if (hist->count >= UNDO_LIMIT) {
    free(hist->entries[0].state);
    hist->entries[0].state = NULL;
    for (int i = 1; i < hist->count; i++) {
      hist->entries[i - 1] = hist->entries[i];
    }
    hist->count--;
  }
  Store *copy = (Store *)malloc(sizeof(Store));
  if (copy == NULL) {
    return;
  }
  *copy = *state;
  Snapshot *slot = &hist->entries[hist->count];
  snprintf(slot->action, sizeof(slot->action), "%s", action);
  slot->state = copy;
  hist->count++;
}

int undo_snapshot(History *hist, Store *state, char *action_out, int out_size) {
  if (hist->count == 0) {
    return 0;
  }
  hist->count--;
  Snapshot *slot = &hist->entries[hist->count];
  *state = *slot->state;
  if (out_size > 0) {
    snprintf(action_out, (size_t)out_size, "%s", slot->action);
  }
  free(slot->state);
  slot->state = NULL;
  return 1;
}
