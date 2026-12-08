#include "common.h"

void jrn_init(Journal *journal) { journal->n = 0; }

void jrn_dispose(Journal *journal) {
  for (int i = 0; i < journal->n; ++i) dom_free(&journal->items[i]);
  journal->n = 0;
}

bool jrn_record(Journal *journal, const State *state, const Registry *registry) {
  if (journal->n >= MAX_SNAPSHOTS) return false;
  Snapshot *slot = &journal->items[journal->n];
  dom_capture(state, registry, slot);
  if (registry->n > 0 && slot->items == NULL) return false;
  journal->n += 1;
  return true;
}

bool jrn_reset(Journal *journal, const State *state, const Registry *registry) {
  jrn_dispose(journal);
  return jrn_record(journal, state, registry);
}

int jrn_version(const Journal *journal) { return journal->n - 1; }

Snapshot *jrn_rollback(Journal *journal, int64_t steps) {
  if (steps < 0 || steps > (int64_t)jrn_version(journal)) return NULL;
  int target = journal->n - 1 - (int)steps;
  for (int i = target + 1; i < journal->n; ++i) dom_free(&journal->items[i]);
  journal->n = target + 1;
  return &journal->items[target];
}
