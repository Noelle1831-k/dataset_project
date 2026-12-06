#include "app.h"

int history_push(State *st, History *hist) {
  State *copy = NULL;
  if (hist->depth >= UNDO_DEPTH) {
    free(hist->items[0]);
    for (int i = 1; i < hist->depth; i += 1) {
      hist->items[i - 1] = hist->items[i];
    }
    hist->depth -= 1;
  }
  copy = (State *)malloc(sizeof(State));
  if (copy == NULL) {
    return 0;
  }
  memcpy(copy, st, sizeof(State));
  hist->items[hist->depth] = copy;
  hist->depth += 1;
  return 1;
}

int history_undo(State *st, History *hist) {
  State *snap = NULL;
  if (hist->depth <= 0) {
    return -1;
  }
  snap = hist->items[hist->depth - 1];
  memcpy(st, snap, sizeof(State));
  free(snap);
  hist->depth -= 1;
  return hist->depth;
}

void history_free(History *hist) {
  for (int i = 0; i < hist->depth; i += 1) {
    free(hist->items[i]);
    hist->items[i] = NULL;
  }
  hist->depth = 0;
}

void cmd_undo(State *st, History *hist, const Tokens *args) {
  int left = 0;
  if (args->count != 0) {
    emit_err("ARGS");
    return;
  }
  left = history_undo(st, hist);
  if (left < 0) {
    emit_err("NO_UNDO");
    return;
  }
  printf("OK UNDO %d\n", left);
}
