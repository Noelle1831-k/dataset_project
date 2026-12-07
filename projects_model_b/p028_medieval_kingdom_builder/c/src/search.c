#include "common.h"

static int64_t score_of(const Structure *item) {
  return SCORE_PER_LEVEL[item->kind] * item->level;
}

static int cmp_score(const void *a, const void *b) {
  const Structure *left = (const Structure *)a;
  const Structure *right = (const Structure *)b;
  int64_t left_score = score_of(left);
  int64_t right_score = score_of(right);
  if (left_score != right_score) {
    return left_score > right_score ? -1 : 1;
  }
  if (left->level != right->level) {
    return left->level > right->level ? -1 : 1;
  }
  if (left->sid != right->sid) {
    return left->sid < right->sid ? -1 : 1;
  }
  return 0;
}

static int cmp_level(const void *a, const void *b) {
  const Structure *left = (const Structure *)a;
  const Structure *right = (const Structure *)b;
  if (left->level != right->level) {
    return left->level > right->level ? -1 : 1;
  }
  if (score_of(left) != score_of(right)) {
    return score_of(left) > score_of(right) ? -1 : 1;
  }
  if (left->sid != right->sid) {
    return left->sid < right->sid ? -1 : 1;
  }
  return 0;
}

static int cmp_id(const void *a, const void *b) {
  const Structure *left = (const Structure *)a;
  const Structure *right = (const Structure *)b;
  if (left->sid != right->sid) {
    return left->sid < right->sid ? -1 : 1;
  }
  return 0;
}

bool srch_valid_sort(const char *mode) {
  return strcmp(mode, "score") == 0 || strcmp(mode, "level") == 0 ||
         strcmp(mode, "id") == 0;
}

int srch_filter(const Structure *items, int count, int kind, int64_t minlevel,
                Structure *out) {
  int index = 0;
  int selected = 0;
  for (index = 0; index < count; ++index) {
    if (kind >= 0 && items[index].kind != kind) {
      continue;
    }
    if (items[index].level < minlevel) {
      continue;
    }
    out[selected] = items[index];
    selected += 1;
  }
  return selected;
}

void srch_sort(Structure *items, int count, const char *mode) {
  if (count < 2) {
    return;
  }
  if (strcmp(mode, "id") == 0) {
    qsort(items, (size_t)count, sizeof(Structure), cmp_id);
  } else if (strcmp(mode, "level") == 0) {
    qsort(items, (size_t)count, sizeof(Structure), cmp_level);
  } else {
    qsort(items, (size_t)count, sizeof(Structure), cmp_score);
  }
}

int srch_top_k(int count, int64_t limit) {
  if (limit < 1 || count <= (int)limit) {
    return count;
  }
  return (int)limit;
}
