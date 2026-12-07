#include "common.h"

StatusCode jrn_init(Journal *journal, int capacity) {
  journal->items = (Registry *)malloc(sizeof(Registry) * (size_t)capacity);
  if (journal->items == NULL) {
    journal->count = 0;
    journal->cap = 0;
    return ST_STATE;
  }
  journal->count = 0;
  journal->cap = capacity;
  return ST_OK;
}

void jrn_free(Journal *journal) {
  int index;
  for (index = 0; index < journal->count; index += 1) {
    reg_free(&journal->items[index]);
  }
  free(journal->items);
  journal->items = NULL;
  journal->count = 0;
  journal->cap = 0;
}

StatusCode jrn_capture(Journal *journal, const Registry *reg) {
  StatusCode status;
  if (journal->count >= journal->cap && journal->count > 0) {
    reg_free(&journal->items[0]);
    memmove(journal->items, journal->items + 1,
            sizeof(Registry) * (size_t)(journal->count - 1));
    journal->count -= 1;
  }
  status = reg_copy(&journal->items[journal->count], reg);
  if (status != ST_OK) {
    return status;
  }
  journal->count += 1;
  return ST_OK;
}

int jrn_depth(const Journal *journal) {
  return journal->count;
}

StatusCode jrn_target(const Journal *journal, int steps, Registry *out) {
  if (steps <= 0 || steps > journal->count) {
    return ST_RANGE;
  }
  return reg_copy(out, &journal->items[journal->count - steps]);
}

StatusCode jrn_rewind(Journal *journal, int steps) {
  int index;
  if (steps <= 0 || steps > journal->count) {
    return ST_RANGE;
  }
  for (index = 0; index < steps; index += 1) {
    journal->count -= 1;
    reg_free(&journal->items[journal->count]);
  }
  return ST_OK;
}
