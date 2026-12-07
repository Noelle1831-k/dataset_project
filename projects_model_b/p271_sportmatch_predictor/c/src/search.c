#include "common.h"

static bool scored_row(const Match *match) {
  return match->status != MATCH_PENDING;
}

static int cmp_probability(const void *left, const void *right) {
  const Match *a = *(const Match *const *)left;
  const Match *b = *(const Match *const *)right;

  if (a->p_home != b->p_home) {
    return a->p_home > b->p_home ? -1 : 1;
  }
  return strcmp(a->mid, b->mid);
}

static int cmp_score(const void *left, const void *right) {
  const Match *a = *(const Match *const *)left;
  const Match *b = *(const Match *const *)right;

  if (a->score != b->score) {
    return a->score > b->score ? -1 : 1;
  }
  return strcmp(a->mid, b->mid);
}

int srch_scored(const Registry *reg, const Match **rows, int cap) {
  int count = 0;

  for (int i = 0; i < reg->count && count < cap; ++i) {
    if (scored_row(&reg->items[i])) {
      rows[count] = &reg->items[i];
      count += 1;
    }
  }
  return count;
}

void srch_filter(const Registry *reg, const char *sport, int64_t minimum,
                 const Match **rows, int cap, int *count) {
  int total = srch_scored(reg, rows, cap);

  *count = 0;
  for (int i = 0; i < total; ++i) {
    if (strcmp(rows[i]->sport, sport) != 0) {
      continue;
    }
    if (rows[i]->p_home < minimum) {
      continue;
    }
    rows[*count] = rows[i];
    *count += 1;
  }
  qsort(rows, (size_t)*count, sizeof(rows[0]), cmp_probability);
}

void srch_leaderboard(const Registry *reg, int64_t limit, const Match **rows, int cap, int *count) {
  *count = 0;
  for (int i = 0; i < reg->count && *count < cap; ++i) {
    if (reg->items[i].status == MATCH_RESOLVED) {
      rows[*count] = &reg->items[i];
      *count += 1;
    }
  }
  qsort(rows, (size_t)*count, sizeof(rows[0]), cmp_score);
  if (limit < *count) {
    *count = (int)limit;
  }
}

const Match *srch_best(const Registry *reg) {
  const Match *best = NULL;

  for (int i = 0; i < reg->count; ++i) {
    const Match *match = &reg->items[i];
    if (match->status != MATCH_RESOLVED) {
      continue;
    }
    if (best == NULL || match->score > best->score) {
      best = match;
    } else if (match->score == best->score && strcmp(match->mid, best->mid) < 0) {
      best = match;
    }
  }
  return best;
}
