#include "common.h"

static int cmp_time_key(const void *left, const void *right) {
  const RunRecord *a = *(const RunRecord *const *)left;
  const RunRecord *b = *(const RunRecord *const *)right;
  if (a->time != b->time) {
    return a->time < b->time ? -1 : 1;
  }
  if (a->seq != b->seq) {
    return a->seq < b->seq ? -1 : 1;
  }
  return strcmp(a->vid, b->vid);
}

static int cmp_filter_key(const void *left, const void *right) {
  const RunRecord *a = *(const RunRecord *const *)left;
  const RunRecord *b = *(const RunRecord *const *)right;
  if (a->time != b->time) {
    return a->time < b->time ? -1 : 1;
  }
  int by_vid = strcmp(a->vid, b->vid);
  if (by_vid != 0) {
    return by_vid < 0 ? -1 : 1;
  }
  int by_stage = strcmp(a->stage, b->stage);
  if (by_stage != 0) {
    return by_stage < 0 ? -1 : 1;
  }
  return a->seq < b->seq ? -1 : 1;
}

int srch_leaderboard(const Registry *reg, const char *stage, int64_t top_k,
                     const RunRecord **out, int cap) {
  int count = 0;
  for (int i = 0; i < reg->result_count && count < cap; i++) {
    if (strcmp(reg->results[i].stage, stage) == 0) {
      out[count] = &reg->results[i];
      count++;
    }
  }
  qsort((void *)out, (size_t)count, sizeof(out[0]), cmp_time_key);
  if ((int64_t)count > top_k) {
    count = (int)top_k;
  }
  return count;
}

int srch_filter(const Registry *reg, const char *cls, int64_t max_time,
                const RunRecord **out, int cap) {
  int count = 0;
  for (int i = 0; i < reg->result_count && count < cap; i++) {
    const RunRecord *record = &reg->results[i];
    if (record->time > max_time) {
      continue;
    }
    if (strcmp(cls, "all") != 0) {
      int index = reg_find(reg, record->vid);
      if (index < 0 || strcmp(reg->vehicles[index].cls, cls) != 0) {
        continue;
      }
    }
    out[count] = record;
    count++;
  }
  qsort((void *)out, (size_t)count, sizeof(out[0]), cmp_filter_key);
  return count;
}

int srch_best_by_stage(const Registry *reg, const RunRecord **out, int cap) {
  int produced = 0;
  for (int s = 0; s < DOM_STAGE_COUNT && produced < cap; s++) {
    const char *stage = dom_stage_at(s);
    const RunRecord *pool[MAX_RESULTS];
    int count = 0;
    for (int i = 0; i < reg->result_count && count < MAX_RESULTS; i++) {
      if (strcmp(reg->results[i].stage, stage) == 0) {
        pool[count] = &reg->results[i];
        count++;
      }
    }
    if (count == 0) {
      continue;
    }
    qsort((void *)pool, (size_t)count, sizeof(pool[0]), cmp_time_key);
    out[produced] = pool[0];
    produced++;
  }
  return produced;
}

int srch_scan_rig(const Registry *reg, const char *vid, const RunRecord **out,
                  int cap) {
  int count = 0;
  for (int i = 0; i < reg->result_count && count < cap; i++) {
    if (strcmp(reg->results[i].vid, vid) == 0) {
      out[count] = &reg->results[i];
      count++;
    }
  }
  qsort((void *)out, (size_t)count, sizeof(out[0]), cmp_time_key);
  return count;
}
