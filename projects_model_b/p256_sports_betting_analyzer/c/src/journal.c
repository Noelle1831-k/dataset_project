#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

static bool jrn_empty(const Journal *journal) { return journal->count == 0; }

void jrn_capture(Journal *journal, const Snapshot *snapshot) {
  if (journal->count >= MAX_HISTORY) {
    for (int i = 0; i < journal->count - 1; ++i) journal->items[i] = journal->items[i + 1];
    journal->count -= 1;
  }
  journal->items[journal->count++] = *snapshot;
}

StatusCode jrn_rewind(Journal *journal, int steps, RewindResult *out) {
  if (jrn_empty(journal)) return ST_EMPTY;
  int actual = steps < journal->count ? steps : journal->count;
  out->actual = actual;
  for (int i = 0; i < actual; ++i) {
    out->state = journal->items[journal->count - 1];
    journal->count -= 1;
  }
  return ST_OK;
}

int jrn_depth(const Journal *journal) { return journal->count; }
