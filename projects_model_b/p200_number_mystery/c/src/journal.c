#include "common.h"

void jrn_clear(Journal *journal)
{
  journal->count = 0;
}

void jrn_push(Journal *journal, const Snapshot *snapshot)
{
  if (journal->count >= MAX_RECORDS) {
    memmove(&journal->records[0], &journal->records[1],
            (size_t)(MAX_RECORDS - 1) * sizeof(Snapshot));
    journal->count = MAX_RECORDS - 1;
  }
  journal->records[journal->count] = *snapshot;
  journal->count++;
}

bool jrn_pop(Journal *journal, Snapshot *out)
{
  if (journal->count <= 0) {
    return false;
  }
  journal->count--;
  *out = journal->records[journal->count];
  return true;
}

int jrn_count(const Journal *journal)
{
  return journal->count;
}
