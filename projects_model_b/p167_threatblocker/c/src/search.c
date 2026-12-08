#include "common.h"

static bool spec_matches(const Entity *entity, const SearchSpec *spec) {
  int64_t score = dom_score(entity);
  if (spec->has_channel && strcmp(entity->channel, spec->channel) != 0) {
    return false;
  }
  if (spec->has_status && strcmp(entity->status, spec->status) != 0) {
    return false;
  }
  return score >= spec->min_score && score <= spec->max_score;
}

static int compare_rows(const Entity *left, const Entity *right, SortMode mode) {
  int by_id;
  if (mode == SORT_ID) {
    return strcmp(left->id, right->id);
  }
  if (mode == SORT_BYTES) {
    if (left->nbytes != right->nbytes) {
      return left->nbytes > right->nbytes ? -1 : 1;
    }
  } else {
    int64_t a = dom_score(left);
    int64_t b = dom_score(right);
    if (a != b) {
      return a > b ? -1 : 1;
    }
  }
  by_id = strcmp(left->id, right->id);
  return by_id;
}

int srch_select(const Entity *items, int count, const SearchSpec *spec,
                Entity **out, int max_out) {
  int picked = 0;
  for (int i = 0; i < count && picked < max_out; ++i) {
    if (spec_matches(&items[i], spec)) {
      out[picked] = (Entity *)&items[i];
      picked += 1;
    }
  }
  for (int i = 1; i < picked; ++i) {
    Entity *held = out[i];
    int j = i - 1;
    while (j >= 0 && compare_rows(out[j], held, spec->sort) > 0) {
      out[j + 1] = out[j];
      --j;
    }
    out[j + 1] = held;
  }
  if (spec->limit > 0 && picked > spec->limit) {
    picked = (int)spec->limit;
  }
  return picked;
}
