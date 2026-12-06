#include "app.h"

/* Deterministic multi-key ranking of confirmed boxes. */

int confirmed_boxes(State *state, Box **out, int max_out) {
  int count = 0;
  int i = 0;
  while (i < state->box_count) {
    Box *box = &state->boxes[i];
    if (box->status == STATUS_CONFIRMED) {
      if (count < max_out) {
        out[count] = box;
        count += 1;
      }
    }
    i += 1;
  }
  return count;
}

static bool rank_after(const Box *left, const Box *right) {
  if (left->total != right->total) {
    return left->total < right->total;
  }
  if (left->slot != right->slot) {
    return left->slot > right->slot;
  }
  return left->id > right->id;
}

int rank_confirmed(State *state, int limit, Box **out, int max_out) {
  int count = confirmed_boxes(state, out, max_out);
  int i = 1;
  while (i < count) {
    Box *key = out[i];
    int j = i - 1;
    while (j >= 0 && rank_after(out[j], key)) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = key;
    i += 1;
  }
  if (count > limit) {
    count = limit;
  }
  return count;
}

void slot_load(State *state, int slots[7]) {
  int i = 0;
  while (i < state->box_count) {
    Box *box = &state->boxes[i];
    if (box->status == STATUS_CONFIRMED) {
      if (box->slot >= 1 && box->slot < 7) {
        slots[box->slot] += 1;
      }
    }
    i += 1;
  }
}
