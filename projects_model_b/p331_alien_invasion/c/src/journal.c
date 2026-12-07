#include "common.h"

void jrn_clear(Journal *journal) { journal->count = 0; }

static void jrn_assign(State *target, const State *source) {
  *target = *source;
}

static int jrn_capacity(void) { return MAX_JOURNAL; }

int jrn_record(Journal *journal, const State *state) {
  if (journal->count >= jrn_capacity()) return 0;
  jrn_assign(&journal->frames[journal->count], state);
  journal->count++;
  return 1;
}

static int jrn_count(const Journal *journal) { return journal->count; }

static void jrn_trim(Journal *journal, int count) { journal->count = count; }

int jrn_has_frames(const Journal *journal) { return jrn_count(journal) > 0; }

int jrn_available(const Journal *journal) { return jrn_count(journal); }

int jrn_rollback(Journal *journal, int steps, State *restored) {
  if (!jrn_has_frames(journal) || steps < 1 || steps > jrn_count(journal)) return 0;
  int index = jrn_count(journal) - steps;
  *restored = journal->frames[index];
  jrn_trim(journal, index);
  return 1;
}
