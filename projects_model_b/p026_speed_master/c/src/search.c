#include "common.h"

static int compare_entries(const void *left_raw, const void *right_raw) {
  const RankEntry *left = (const RankEntry *)left_raw;
  const RankEntry *right = (const RankEntry *)right_raw;
  int by_id;
  if (left->best != right->best) {
    return left->best < right->best ? -1 : 1;
  }
  by_id = strcmp(left->car, right->car);
  return by_id;
}

StatusCode srch_rank(const Registry *reg, const char *track_id, int64_t limit,
                     RankEntry *entries, int *entry_count) {
  int index;
  int count = 0;
  for (index = 0; index < reg->lap_count; index += 1) {
    const Lap *lap = &reg->laps[index];
    int slot;
    bool found = false;
    if (strcmp(lap->track, track_id) != 0) {
      continue;
    }
    for (slot = 0; slot < count; slot += 1) {
      if (strcmp(entries[slot].car, lap->car) == 0) {
        if (lap->time < entries[slot].best) {
          entries[slot].best = lap->time;
        }
        found = true;
        break;
      }
    }
    if (!found) {
      memcpy(entries[count].car, lap->car, strlen(lap->car) + 1);
      entries[count].best = lap->time;
      count += 1;
    }
  }
  qsort(entries, (size_t)count, sizeof(RankEntry), compare_entries);
  if ((int64_t)count > limit) {
    count = (int)limit;
  }
  *entry_count = count;
  return ST_OK;
}

StatusCode srch_format_rank(const Registry *reg, const char *track_id,
                            const RankEntry *entries, int entry_count, LineBuf *out) {
  int index;
  for (index = 0; index < entry_count; index += 1) {
    char line[128];
    int laps = reg_count_laps_of_car(reg, entries[index].car, track_id);
    snprintf(line, sizeof(line), "RANK pos=%d car=%s best=%" PRId64 " laps=%d", index + 1,
             entries[index].car, entries[index].best, laps);
    lb_push(out, line);
  }
  return ST_OK;
}
