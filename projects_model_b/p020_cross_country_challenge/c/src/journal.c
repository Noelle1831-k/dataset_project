#include "common.h"

void jrn_init(Journal *journal) {
  journal->head = 0;
  journal->count = 0;
}

int jrn_size(const Journal *journal) {
  return journal->count;
}

void jrn_record(Journal *journal, const char *label, const Registry *reg) {
  JournalEntry entry;
  memset(&entry, 0, sizeof(entry));
  snprintf(entry.label, sizeof(entry.label), "%s", label);
  reg_snapshot(reg, &entry.snapshot);
  if (journal->count < JOURNAL_CAP) {
    int slot = (journal->head + journal->count) % JOURNAL_CAP;
    journal->entries[slot] = entry;
    journal->count++;
    return;
  }
  journal->entries[journal->head] = entry;
  journal->head = (journal->head + 1) % JOURNAL_CAP;
}

StatusCode jrn_revert(Journal *journal, Registry *reg, int64_t count,
                      int *reverted) {
  if (journal->count == 0) {
    *reverted = 0;
    return ST_EMPTY;
  }
  int done = 0;
  while (done < count && journal->count > 0) {
    int slot = (journal->head + journal->count - 1) % JOURNAL_CAP;
    reg_restore(reg, &journal->entries[slot].snapshot);
    journal->count--;
    done++;
  }
  *reverted = done;
  return ST_OK;
}
