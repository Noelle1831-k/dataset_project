#include "common.h"

void jrn_init(JournalLog *journal) {
  journal->depth = 0;
}

StatusCode jrn_record_restore(JournalLog *journal, const Threat *previous) {
  if (journal->depth >= MAX_JOURNAL) {
    return ST_FULL;
  }
  journal->entries[journal->depth].is_delete = false;
  journal->entries[journal->depth].previous = *previous;
  journal->depth++;
  return ST_OK;
}

StatusCode jrn_record_delete(JournalLog *journal, const Threat *previous) {
  if (journal->depth >= MAX_JOURNAL) {
    return ST_FULL;
  }
  journal->entries[journal->depth].is_delete = true;
  journal->entries[journal->depth].previous = *previous;
  journal->depth++;
  return ST_OK;
}

int jrn_depth(const JournalLog *journal) {
  return journal->depth;
}

StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int count,
                        int *applied, int *remaining) {
  int steps = 0;
  while (steps < count && journal->depth > 0) {
    journal->depth--;
    JournalEntry entry = journal->entries[journal->depth];
    if (entry.is_delete) {
      (void)reg_remove(registry, entry.previous.id);
    } else {
      (void)reg_put(registry, &entry.previous);
    }
    steps++;
  }
  *applied = steps;
  *remaining = journal->depth;
  return ST_OK;
}
