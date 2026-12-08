#include "common.h"

int jrn_reset(Journal *journal, const Snapshot *snapshot) {
  journal->count = 1;
  journal->snaps[0] = *snapshot;
  return 0;
}

int jrn_commit(Journal *journal, const Snapshot *snapshot) {
  if (journal->count >= MAX_SNAPSHOTS) {
    memmove(&journal->snaps[1], &journal->snaps[2],
            (size_t)(journal->count - 2) * sizeof(Snapshot));
    journal->count -= 1;
  }
  journal->snaps[journal->count] = *snapshot;
  journal->count += 1;
  return journal->count - 1;
}

int jrn_undo(Journal *journal, int steps, Snapshot *restored) {
  int target = journal->count - 1 - steps;
  if (target < 0) return 0;
  *restored = journal->snaps[target];
  journal->count = target + 1;
  return 1;
}

int jrn_revision(const Journal *journal) { return journal->count - 1; }
