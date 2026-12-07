#include "common.h"

void jrn_init(Journal *journal) {
  journal->entries = NULL;
  journal->count = 0;
  journal->capacity = 0;
}

void jrn_record(Journal *journal, char *snapshot) {
  if (journal->count >= journal->capacity) {
    int next = journal->capacity == 0 ? 64 : journal->capacity * 2;
    char **grown = realloc(journal->entries, sizeof(char *) * (size_t)next);
    if (grown == NULL) {
      free(snapshot);
      return;
    }
    journal->entries = grown;
    journal->capacity = next;
  }
  journal->entries[journal->count] = snapshot;
  journal->count++;
}

int jrn_depth(const Journal *journal) { return journal->count; }

StatusCode jrn_replay(Journal *journal, int steps, Registry *out) {
  Registry decoded;
  int applied = 0;
  if (journal->count == 0) {
    return ST_EMPTY;
  }
  reg_init(&decoded);
  while (applied < steps && journal->count > 0) {
    char *snapshot = NULL;
    StatusCode status = ST_OK;
    journal->count--;
    snapshot = journal->entries[journal->count];
    status = dom_decode(snapshot, &decoded);
    free(snapshot);
    if (status != ST_OK) {
      return status;
    }
    applied++;
  }
  *out = decoded;
  return ST_OK;
}

void jrn_free(Journal *journal) {
  int index = 0;
  for (index = 0; index < journal->count; index++) {
    free(journal->entries[index]);
  }
  free(journal->entries);
  journal->entries = NULL;
  journal->count = 0;
  journal->capacity = 0;
}
