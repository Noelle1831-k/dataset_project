#include "common.h"

StatusCode jrn_init(Journal *journal, size_t capacity) {
  journal->entries = NULL;
  journal->count = 0;
  journal->cap = 0;
  if (capacity > JOURNAL_LIMIT) {
    capacity = JOURNAL_LIMIT;
  }
  if (capacity > 0) {
    journal->entries = (Snapshot *)calloc(capacity, sizeof(Snapshot));
    if (journal->entries == NULL) {
      return ST_INTERNAL;
    }
    journal->cap = capacity;
  }
  return ST_OK;
}

void jrn_free(Journal *journal) {
  free(journal->entries);
  journal->entries = NULL;
  journal->count = 0;
  journal->cap = 0;
}

void jrn_clear(Journal *journal) {
  journal->count = 0;
}

static StatusCode jrn_grow(Journal *journal) {
  size_t next = journal->cap == 0 ? 64 : journal->cap * 2;
  if (next > JOURNAL_LIMIT) {
    next = JOURNAL_LIMIT;
  }
  if (next <= journal->cap) {
    return ST_OK;
  }
  Snapshot *entries = (Snapshot *)realloc(journal->entries, next * sizeof(Snapshot));
  if (entries == NULL) {
    return ST_INTERNAL;
  }
  journal->entries = entries;
  journal->cap = next;
  return ST_OK;
}

StatusCode jrn_record(Journal *journal, const char *label, const State *state,
                      const Registry *reg) {
  if (journal->count == JOURNAL_LIMIT) {
    memmove(&journal->entries[0], &journal->entries[1],
            (JOURNAL_LIMIT - 1) * sizeof(Snapshot));
    journal->count--;
  }
  if (journal->count == journal->cap) {
    StatusCode status = jrn_grow(journal);
    if (status != ST_OK) {
      return status;
    }
  }
  Snapshot *snap = &journal->entries[journal->count];
  snprintf(snap->label, sizeof(snap->label), "%s", label);
  snap->state = *state;
  snap->n_items = reg->count;
  for (int i = 0; i < reg->count; i++) {
    snap->items[i] = reg->items[i];
  }
  journal->count++;
  return ST_OK;
}

StatusCode jrn_drop_last(Journal *journal) {
  if (journal->count == 0) {
    return ST_EMPTY;
  }
  journal->count--;
  return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
  return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int count, Snapshot *out) {
  if (count < 1) {
    return ST_BAD_ARG;
  }
  if ((size_t)count > journal->count) {
    return ST_EMPTY;
  }
  size_t index = journal->count - (size_t)count;
  *out = journal->entries[index];
  journal->count = index;
  return ST_OK;
}
