#include "common.h"

void jrn_init(Journal *journal) {
  memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
  for (size_t index = 0; index < journal->snapshot_count; index += 1) {
    reg_free(&journal->snapshots[index]);
  }
  free(journal->snapshots);
  journal->snapshots = NULL;
  journal->snapshot_count = 0;
  journal->snapshot_cap = 0;
}

static bool jrn_reserve(Journal *journal, size_t needed) {
  if (needed <= journal->snapshot_cap) return true;
  size_t next_cap = journal->snapshot_cap == 0 ? 4 : journal->snapshot_cap * 2;
  while (next_cap < needed) next_cap *= 2;
  Registry *grown = (Registry *)realloc(journal->snapshots, next_cap * sizeof(Registry));
  if (grown == NULL) return false;
  journal->snapshots = grown;
  journal->snapshot_cap = next_cap;
  return true;
}

bool jrn_capture(Journal *journal, const Registry *registry) {
  if (!jrn_reserve(journal, journal->snapshot_count + 1)) return false;
  Registry *slot = &journal->snapshots[journal->snapshot_count];
  reg_init(slot);
  if (!reg_copy(slot, registry)) return false;
  journal->snapshot_count += 1;
  return true;
}

bool jrn_can_rollback(const Journal *journal, int64_t steps) {
  return steps > 0 && (size_t)steps <= journal->snapshot_count;
}

bool jrn_unwind(Journal *journal, int64_t steps, Registry *out) {
  if (!jrn_can_rollback(journal, steps)) return false;
  size_t start = journal->snapshot_count - (size_t)steps;
  Registry moved = journal->snapshots[start];
  journal->snapshots[start].teams = NULL;
  journal->snapshots[start].team_count = 0;
  journal->snapshots[start].team_cap = 0;
  for (size_t index = start + 1; index < journal->snapshot_count; index += 1) {
    reg_free(&journal->snapshots[index]);
  }
  journal->snapshot_count = start;
  *out = moved;
  return true;
}
