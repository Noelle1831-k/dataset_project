#include "common.h"

void jrn_init(Journal *journal, const Registry *base) {
  journal->total = 0;
  for (int i = 0; i < MAX_SNAPSHOTS; ++i) {
    journal->states[i].items = NULL;
    journal->states[i].count = 0;
    journal->states[i].capacity = 0;
  }
  if (reg_snapshot(base, &journal->states[0])) {
    journal->total = 1;
  }
}

void jrn_free(Journal *journal) {
  for (int i = 0; i < journal->total; ++i) {
    reg_free(&journal->states[i]);
  }
  journal->total = 0;
}

int jrn_depth(const Journal *journal) {
  return journal->total - 1;
}

void jrn_record(Journal *journal, const Registry *reg) {
  if (journal->total >= MAX_SNAPSHOTS) {
    reg_free(&journal->states[1]);
    for (int i = 2; i < journal->total; ++i) {
      journal->states[i - 1] = journal->states[i];
    }
    journal->total -= 1;
  }
  if (journal->total < MAX_SNAPSHOTS && reg_snapshot(reg, &journal->states[journal->total])) {
    journal->total += 1;
  }
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *restored) {
  if (steps < 1 || steps > (int64_t)jrn_depth(journal)) {
    return false;
  }
  const int target = journal->total - 1 - (int)steps;
  if (!reg_restore(reg, &journal->states[target])) {
    return false;
  }
  for (int i = target + 1; i < journal->total; ++i) {
    reg_free(&journal->states[i]);
  }
  journal->total = target + 1;
  *restored = (int64_t)reg->count;
  return true;
}
