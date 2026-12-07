#include "common.h"

void jrn_init(Journal *j) {
  j->head = 0;
  j->count = 0;
}

static void jrn_push(Journal *j, const JournalEntry *entry) {
  if (j->count == JOURNAL_CAP) {
    j->head = (j->head + 1) % JOURNAL_CAP;
    j->count -= 1;
  }
  int slot = (j->head + j->count) % JOURNAL_CAP;
  j->items[slot] = *entry;
  j->count += 1;
}

void jrn_record_register(Journal *j, const Article *a) {
  JournalEntry entry;
  memset(&entry, 0, sizeof(entry));
  snprintf(entry.kind, sizeof(entry.kind), "%s", "reg");
  snprintf(entry.hid, MAX_ID, "%s", a->hid);
  jrn_push(j, &entry);
}

void jrn_record_update(Journal *j, const Article *a, const Article *before) {
  JournalEntry entry;
  memset(&entry, 0, sizeof(entry));
  snprintf(entry.kind, sizeof(entry.kind), "%s", "upd");
  snprintf(entry.hid, MAX_ID, "%s", a->hid);
  entry.before = *before;
  entry.has_before = true;
  jrn_push(j, &entry);
}

void jrn_record_remove(Journal *j, const Article *a) {
  JournalEntry entry;
  memset(&entry, 0, sizeof(entry));
  snprintf(entry.kind, sizeof(entry.kind), "%s", "rem");
  snprintf(entry.hid, MAX_ID, "%s", a->hid);
  entry.before = *a;
  entry.has_before = true;
  jrn_push(j, &entry);
}

int jrn_depth(const Journal *j) {
  return j->count;
}

bool jrn_pop(Journal *j, JournalEntry *out) {
  if (j->count == 0) return false;
  int slot = (j->head + j->count - 1) % JOURNAL_CAP;
  *out = j->items[slot];
  j->count -= 1;
  return true;
}

StatusCode jrn_replay_hint(const Journal *j, int64_t n) {
  if (n < 1 || n > JOURNAL_CAP) return ST_BAD_ARG;
  if (n > (int64_t)j->count) return ST_EMPTY;
  return ST_OK;
}
