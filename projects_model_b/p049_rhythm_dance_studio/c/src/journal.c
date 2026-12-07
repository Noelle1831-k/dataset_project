#include "common.h"

void jrn_init(Journal *journal) {
  memset(journal, 0, sizeof *journal);
}

void jrn_free(Journal *journal) {
  int i;
  for (i = 0; i < journal->count; ++i) {
    free(journal->records[i].items);
  }
  free(journal->records);
  memset(journal, 0, sizeof *journal);
}

int jrn_depth(const Journal *journal) {
  return journal->count;
}

static bool jrn_grow(Journal *journal, int need) {
  Snapshot *grown;
  int cap;
  if (need <= journal->cap) {
    return true;
  }
  cap = journal->cap == 0 ? 8 : journal->cap;
  while (cap < need) {
    cap *= 2;
  }
  grown = (Snapshot *)realloc(journal->records, (size_t)cap * sizeof(Snapshot));
  if (grown == NULL) {
    return false;
  }
  journal->records = grown;
  journal->cap = cap;
  return true;
}

bool jrn_push(Journal *journal, const DomClass *snap, int count) {
  Snapshot record;
  record.count = count;
  record.items = NULL;
  if (count > 0) {
    record.items = (DomClass *)malloc((size_t)count * sizeof(DomClass));
    if (record.items == NULL) {
      return false;
    }
    memcpy(record.items, snap, (size_t)count * sizeof(DomClass));
  }
  if (journal->count >= JOURNAL_DEPTH) {
    free(journal->records[0].items);
    memmove(journal->records, journal->records + 1,
            (size_t)(journal->count - 1) * sizeof(Snapshot));
    journal->count -= 1;
  }
  if (!jrn_grow(journal, journal->count + 1)) {
    free(record.items);
    return false;
  }
  journal->records[journal->count] = record;
  journal->count += 1;
  return true;
}

bool jrn_rewind(Journal *journal, int64_t steps, DomClass *out, int *out_count) {
  int keep;
  int n = 0;
  int i;
  if (steps < 1 || steps > (int64_t)journal->count) {
    return false;
  }
  keep = journal->count - (int)steps;
  if (keep > 0) {
    n = journal->records[keep - 1].count;
    if (n > 0) {
      memcpy(out, journal->records[keep - 1].items, (size_t)n * sizeof(DomClass));
    }
  }
  for (i = keep; i < journal->count; ++i) {
    free(journal->records[i].items);
  }
  journal->count = keep;
  *out_count = n;
  return true;
}
