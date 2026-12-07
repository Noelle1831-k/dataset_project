#include "common.h"

static int srch_cmp(const void *left, const void *right) {
  const DomClass *a = (const DomClass *)left;
  const DomClass *b = (const DomClass *)right;
  int64_t sa = dom_score(a);
  int64_t sb = dom_score(b);
  if (sa != sb) {
    return sa > sb ? -1 : 1;
  }
  if (a->enrolled != b->enrolled) {
    return a->enrolled > b->enrolled ? -1 : 1;
  }
  return strcmp(a->id, b->id);
}

int srch_filter(const DomClass *items, int count, const char *style,
                int64_t min_level, int64_t max_fee, DomClass *out) {
  int i;
  int hits = 0;
  for (i = 0; i < count; ++i) {
    if (strcmp(style, "*") != 0 && strcmp(items[i].style, style) != 0) {
      continue;
    }
    if (items[i].level < min_level) {
      continue;
    }
    if (items[i].fee > max_fee) {
      continue;
    }
    out[hits] = items[i];
    hits += 1;
  }
  qsort(out, (size_t)hits, sizeof(DomClass), srch_cmp);
  return hits;
}

int srch_leaderboard(const DomClass *items, int count, int top, DomClass *out) {
  int i;
  int n = 0;
  for (i = 0; i < count && n < MAX_CLASSES; ++i) {
    out[n] = items[i];
    n += 1;
  }
  qsort(out, (size_t)n, sizeof(DomClass), srch_cmp);
  if (n > top) {
    n = top;
  }
  return n;
}
