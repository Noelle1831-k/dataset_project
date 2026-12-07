#include "common.h"

void jrn_init(Journal *journal) {
  journal->entries = NULL;
  journal->depth = 0;
  journal->capacity = 0;
}

int jrn_depth(const Journal *journal) {
  return journal->depth;
}

int jrn_capture(Journal *journal, const Registry *reg) {
  if (journal->depth == journal->capacity) {
    int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
    Snapshot *grown = realloc(journal->entries, (size_t)next * sizeof(Snapshot));
    if (grown == NULL) {
      return ST_INTERNAL;
    }
    journal->entries = grown;
    journal->capacity = next;
  }
  reg_snapshot(reg, &journal->entries[journal->depth]);
  journal->depth++;
  return ST_OK;
}

int jrn_rollback(Journal *journal, int64_t steps, Registry *reg) {
  if (steps < 1 || steps > journal->depth) {
    lex_set_error("JOURNAL");
    return -1;
  }
  int width = (int)steps;
  int start = journal->depth - width;
  reg_restore(reg, &journal->entries[start]);
  journal->depth = start;
  return (int)steps;
}

void jrn_free(Journal *journal) {
  free(journal->entries);
  journal->entries = NULL;
  journal->depth = 0;
  journal->capacity = 0;
}
