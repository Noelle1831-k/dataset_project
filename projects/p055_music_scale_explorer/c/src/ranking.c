#include "app.h"

static int rank_compare(const Scale *left, const Scale *right) {
  if (left->plays != right->plays) {
    if (right->plays > left->plays) {
      return 1;
    }
    return -1;
  }
  return strcmp(left->id, right->id);
}

static void rank_insertion_sort(Scale *arr, int n) {
  int i = 1;
  while (i < n) {
    Scale cur = arr[i];
    int j = i - 1;
    while (j >= 0 && rank_compare(&arr[j], &cur) > 0) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
    i += 1;
  }
}

void top_k(const Store *store, int k) {
  Scale arr[SCALE_CAPACITY];
  int n = store->count;
  int i = 0;
  while (i < n) {
    arr[i] = store->slots[i];
    i += 1;
  }
  rank_insertion_sort(arr, n);
  int limit = k;
  if (limit > n) {
    limit = n;
  }
  int rank = 1;
  while (rank <= limit) {
    const Scale *scale = &arr[rank - 1];
    printf("TOP %d %s %lld\n", rank, scale->id, scale->plays);
    rank += 1;
  }
  printf("END %d\n", limit);
}
