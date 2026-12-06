#include "app.h"

static int list_key_compare(const Scale *left, const Scale *right) {
  int left_count = left->deg_count;
  int right_count = right->deg_count;
  if (left_count != right_count) {
    return left_count - right_count;
  }
  int by_name = strcmp(left->name, right->name);
  if (by_name != 0) {
    return by_name;
  }
  return strcmp(left->id, right->id);
}

void list_scales(const Store *store, int low, int high) {
  int picked[SCALE_CAPACITY];
  int total = 0;
  int i = 0;
  while (i < store->count) {
    int count = store->slots[i].deg_count;
    if (count >= low && count <= high) {
      picked[total] = i;
      total += 1;
    }
    i += 1;
  }
  int a = 1;
  while (a < total) {
    int cur = picked[a];
    int b = a - 1;
    while (b >= 0 && list_key_compare(&store->slots[picked[b]], &store->slots[cur]) > 0) {
      picked[b + 1] = picked[b];
      b -= 1;
    }
    picked[b + 1] = cur;
    a += 1;
  }
  int r = 0;
  while (r < total) {
    const Scale *scale = &store->slots[picked[r]];
    printf("SCALE %s %s %d %d %d %lld\n", scale->id, scale->name, scale->root,
           scale->deg_count, scale_span(scale), scale->plays);
    r += 1;
  }
  printf("END %d\n", total);
}
