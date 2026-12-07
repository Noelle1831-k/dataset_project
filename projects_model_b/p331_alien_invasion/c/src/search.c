#include "common.h"

static int srch_cmp(const void *left, const void *right) {
  const Alien *a = *(Alien * const *)left;
  const Alien *b = *(Alien * const *)right;
  if (a->power != b->power) return a->power < b->power ? 1 : -1;
  if (a->id == b->id) return 0;
  return a->id < b->id ? -1 : 1;
}

void srch_top(Registry *reg, const FilterSpec *spec, ScanResult *result) {
  result->matched = 0;
  result->chosen_count = 0;
  for (int i = 0; i < reg->count; i++) {
    Alien *alien = &reg->items[i];
    if (spec->has_sector && alien->sector != spec->sector) continue;
    if (spec->has_type && strcmp(alien->type, spec->type) != 0) continue;
    if (spec->has_status && strcmp(alien->status, spec->status) != 0) continue;
    if (alien->power < spec->min_power || alien->power > spec->max_power) continue;
    result->chosen[result->chosen_count++] = alien;
  }
  result->matched = result->chosen_count;
  qsort(result->chosen, (size_t)result->chosen_count, sizeof(Alien *), srch_cmp);
  if (result->chosen_count > spec->top) result->chosen_count = spec->top;
}
