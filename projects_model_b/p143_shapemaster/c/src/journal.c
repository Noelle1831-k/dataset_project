#include "common.h"

static StatusCode jrn_reserve(Journal *journal, int needed) {
  Snapshot *grown;
  int capacity;
  if (needed <= journal->cap) return ST_OK;
  capacity = journal->cap > 0 ? journal->cap * 2 : 4;
  while (capacity < needed) capacity *= 2;
  grown = (Snapshot *)realloc(journal->slots, (size_t)capacity * sizeof(Snapshot));
  if (grown == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  journal->slots = grown;
  journal->cap = capacity;
  return ST_OK;
}

StatusCode jrn_init(Journal *journal) {
  journal->slots = NULL;
  journal->count = 0;
  journal->cap = 0;
  if (jrn_reserve(journal, 1) != ST_OK) return ST_BAD_ARG;
  journal->slots[0].items = NULL;
  journal->slots[0].count = 0;
  snprintf(journal->slots[0].label, sizeof(journal->slots[0].label), "%s", "INIT");
  journal->count = 1;
  return ST_OK;
}

StatusCode jrn_record(Journal *journal, const Registry *registry, const char *label) {
  Shape *copy = NULL;
  int count = 0;
  StatusCode status;
  Snapshot *slot;
  status = reg_copy(registry, &copy, &count);
  if (status != ST_OK) return status;
  status = jrn_reserve(journal, journal->count + 1);
  if (status != ST_OK) {
    free(copy);
    return status;
  }
  slot = &journal->slots[journal->count];
  slot->items = copy;
  slot->count = count;
  snprintf(slot->label, sizeof(slot->label), "%s", label);
  journal->count += 1;
  return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, i64 steps, i64 *revision) {
  i64 target;
  int index;
  StatusCode status;
  if (steps < 1) return lex_fail(ST_BAD_ARG, "RANGE");
  target = (i64)journal->count - 1 - steps;
  if (target < 0) return lex_fail(ST_BAD_ARG, "RANGE");
  status = reg_restore(registry, journal->slots[target].items, journal->slots[target].count);
  if (status != ST_OK) return status;
  for (index = (int)target + 1; index < journal->count; ++index) {
    free(journal->slots[index].items);
    journal->slots[index].items = NULL;
    journal->slots[index].count = 0;
  }
  journal->count = (int)target + 1;
  *revision = target;
  return ST_OK;
}

void jrn_free(Journal *journal) {
  int index;
  for (index = 0; index < journal->count; ++index) free(journal->slots[index].items);
  free(journal->slots);
  journal->slots = NULL;
  journal->count = 0;
  journal->cap = 0;
}
