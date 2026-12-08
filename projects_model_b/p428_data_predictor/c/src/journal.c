#include "common.h"

void jrn_init(JrnLog *log) {
  log->len = 0;
}

void jrn_push(JrnLog *log, const char *ident, const char *action, const DomDataset *dataset) {
  if (log->len >= MAX_JOURNAL) {
    memmove(log->entries, log->entries + 1, sizeof(JrnEntry) * (size_t)(MAX_JOURNAL - 1));
    log->len = MAX_JOURNAL - 1;
  }
  JrnEntry *entry = &log->entries[log->len];
  memset(entry, 0, sizeof(*entry));
  strncpy(entry->ident, ident, MAX_ID);
  entry->ident[MAX_ID] = '\0';
  strncpy(entry->action, action, MAX_ACTIONS - 1);
  entry->action[MAX_ACTIONS - 1] = '\0';
  entry->snapshot = *dataset;
  entry->rows = dataset->nrows;
  log->len += 1;
}

bool jrn_pop(JrnLog *log, const char *ident, JrnEntry *out) {
  for (int pos = log->len - 1; pos >= 0; pos -= 1) {
    if (strcmp(log->entries[pos].ident, ident) == 0) {
      *out = log->entries[pos];
      for (int move = pos; move < log->len - 1; move += 1) {
        log->entries[move] = log->entries[move + 1];
      }
      log->len -= 1;
      return true;
    }
  }
  return false;
}

int jrn_depth(const JrnLog *log, const char *ident) {
  int count = 0;
  for (int idx = 0; idx < log->len; idx += 1) {
    if (strcmp(log->entries[idx].ident, ident) == 0) count += 1;
  }
  return count;
}
