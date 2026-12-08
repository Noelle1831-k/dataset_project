#include "common.h"

static bool comes_before(const Facility *left, const Facility *right, const char *sort_key) {
  if (strcmp(sort_key, "id") == 0) return strcmp(left->id, right->id) < 0;
  int64_t a = strcmp(sort_key, "appeal") == 0 ? left->appeal : strcmp(sort_key, "capacity") == 0 ? left->capacity : left->cost;
  int64_t b = strcmp(sort_key, "appeal") == 0 ? right->appeal : strcmp(sort_key, "capacity") == 0 ? right->capacity : right->cost;
  if (a != b) return a > b;
  return strcmp(left->id, right->id) < 0;
}

int srch_select(const Registry *registry, const char *kind, const char *sort_key, int64_t limit, Facility *out) {
  int count = 0;
  for (int i = 0; i < registry->n; ++i) {
    if (strcmp(kind, "all") == 0 || strcmp(registry->items[i].kind, kind) == 0) out[count++] = registry->items[i];
  }
  for (int i = 1; i < count; ++i) {
    Facility item = out[i];
    int pos = i - 1;
    while (pos >= 0 && comes_before(&item, &out[pos], sort_key)) {
      out[pos + 1] = out[pos];
      pos -= 1;
    }
    out[pos + 1] = item;
  }
  if (limit < (int64_t)count) count = (int)limit;
  return count;
}

bool srch_valid_kind(const char *kind) {
  return strcmp(kind, "all") == 0 || strcmp(kind, "hotel") == 0 || strcmp(kind, "restaurant") == 0 || strcmp(kind, "sport") == 0 || strcmp(kind, "spa") == 0;
}

bool srch_valid_sort(const char *sort_key) {
  return strcmp(sort_key, "appeal") == 0 || strcmp(sort_key, "capacity") == 0 || strcmp(sort_key, "cost") == 0 || strcmp(sort_key, "id") == 0;
}
