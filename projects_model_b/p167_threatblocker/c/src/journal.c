#include "common.h"

void jrn_init(Journal *journal) {
  journal->head = 0;
  journal->size = 0;
  for (int i = 0; i < HISTORY_MAX; ++i) {
    journal->counts[i] = 0;
  }
}

void jrn_record(Journal *journal, const Entity *rows, int count) {
  int slot;
  if (count > REG_MAX_ENTITIES) {
    count = REG_MAX_ENTITIES;
  }
  if (journal->size < HISTORY_MAX) {
    slot = (journal->head + journal->size) % HISTORY_MAX;
    journal->size += 1;
  } else {
    slot = journal->head;
    journal->head = (journal->head + 1) % HISTORY_MAX;
  }
  if (count > 0) {
    memcpy(journal->snapshots[slot], rows, (size_t)count * sizeof(Entity));
  }
  journal->counts[slot] = count;
}

int jrn_available(const Journal *journal) {
  return journal->size;
}

bool jrn_rollback(Journal *journal, int steps, Entity *out, int *out_count) {
  int offset;
  int slot;
  int count;
  if (steps <= 0 || steps > journal->size) {
    return false;
  }
  offset = journal->size - steps;
  slot = (journal->head + offset) % HISTORY_MAX;
  count = journal->counts[slot];
  if (count > 0) {
    memcpy(out, journal->snapshots[slot], (size_t)count * sizeof(Entity));
  }
  *out_count = count;
  journal->size = offset;
  return true;
}
