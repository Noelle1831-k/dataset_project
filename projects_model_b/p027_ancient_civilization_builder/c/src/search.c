#include "common.h"

static int64_t g_sort_era = 1;
static int g_sort_desc = 0;
static char g_sort_key[16] = "id";

static int64_t srch_value(const Structure *st) {
  if (strcmp(g_sort_key, "level") == 0) {
    return st->level;
  }
  if (strcmp(g_sort_key, "score") == 0) {
    return dom_structure_value(st);
  }
  if (strcmp(g_sort_key, "output") == 0) {
    return dom_output_total(st, (int)g_sort_era);
  }
  return 0;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
  const Structure *left = (const Structure *)left_ptr;
  const Structure *right = (const Structure *)right_ptr;
  if (strcmp(g_sort_key, "id") == 0) {
    int cmp = strcmp(left->id, right->id);
    if (cmp != 0) {
      return g_sort_desc ? -cmp : cmp;
    }
    return 0;
  }
  int64_t left_key = srch_value(left);
  int64_t right_key = srch_value(right);
  if (left_key != right_key) {
    if (g_sort_desc) {
      return left_key > right_key ? -1 : 1;
    }
    return left_key < right_key ? -1 : 1;
  }
  return strcmp(left->id, right->id);
}

StatusCode srch_filter(const Registry *reg, const char *type, const int *min_level,
                       Structure *out, int *n) {
  int count = 0;
  for (int i = 0; i < reg->count; i++) {
    const Structure *st = &reg->items[i];
    if (type != NULL && strcmp(st->type, type) != 0) {
      continue;
    }
    if (min_level != NULL && st->level < *min_level) {
      continue;
    }
    out[count] = *st;
    count++;
  }
  *n = count;
  return ST_OK;
}

void srch_sort(Structure *items, int n, const char *key, const char *order, int era) {
  snprintf(g_sort_key, sizeof(g_sort_key), "%s", key);
  g_sort_desc = strcmp(order, "desc") == 0;
  g_sort_era = era;
  qsort(items, (size_t)n, sizeof(Structure), srch_compare);
}

int srch_top(Structure *items, int n, int k) {
  (void)items;
  if (k <= 0 || k >= n) {
    return n;
  }
  return k;
}

void srch_row(const Structure *st, int era, char *out, size_t cap) {
  snprintf(out, cap, "ROW id=%s type=%s level=%d output=%" PRId64 " value=%" PRId64, st->id,
           st->type, st->level, dom_output_total(st, era), dom_structure_value(st));
}

bool srch_valid_key(const char *key) {
  return strcmp(key, "id") == 0 || strcmp(key, "level") == 0 || strcmp(key, "score") == 0 ||
         strcmp(key, "output") == 0;
}

bool srch_valid_order(const char *order) {
  return strcmp(order, "asc") == 0 || strcmp(order, "desc") == 0;
}
