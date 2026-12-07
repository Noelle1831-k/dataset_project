#include "common.h"

void jrn_clear(Journal *journal) {
  journal->count = 0;
}

int jrn_size(const Journal *journal) {
  return journal->count;
}

void jrn_record(Journal *journal, const Frame *frame) {
  if (journal->count >= MAX_FRAMES) {
    for (int i = 1; i < journal->count; ++i) {
      journal->frames[i - 1] = journal->frames[i];
    }
    journal->count -= 1;
  }
  journal->frames[journal->count] = *frame;
  journal->count += 1;
}

StatusCode jrn_rewind(Journal *journal, int steps, Frame *out) {
  if (steps <= 0 || steps > journal->count) {
    return journal->count == 0 ? ST_EMPTY : ST_RANGE;
  }
  int offset = journal->count - steps;
  *out = journal->frames[offset];
  journal->count = offset;
  return ST_OK;
}
