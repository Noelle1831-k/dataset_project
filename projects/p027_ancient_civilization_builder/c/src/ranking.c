#include "app.h"

static int better(const Item *a, const Item *b) {
  int left = structure_score(a);
  int right = structure_score(b);
  if (left > right) {
    return 1;
  }
  if (left < right) {
    return 0;
  }
  if (a->id < b->id) {
    return 1;
  }
  return 0;
}

static void sort_by_score(Item *buffer, int count) {
  int i = 1;
  while (i < count) {
    Item key = buffer[i];
    int j = i - 1;
    while (j >= 0 && better(&key, &buffer[j])) {
      buffer[j + 1] = buffer[j];
      j -= 1;
    }
    buffer[j + 1] = key;
    i += 1;
  }
}

void print_rank(const State *st, int k) {
  static Item buffer[MAX_ITEMS];
  int count = 0;
  int i = 0;
  while (i < st->count) {
    if (st->items[i].active) {
      buffer[count] = st->items[i];
      count += 1;
    }
    i += 1;
  }
  sort_by_score(buffer, count);
  int picked = 0;
  i = 0;
  while (i < count && picked < k) {
    printf("%d %d\n", buffer[i].id, structure_score(&buffer[i]));
    picked += 1;
    i += 1;
  }
  printf("END %d\n", picked);
}

const Item *best_structure(const State *st, int *score) {
  const Item *best = NULL;
  int best_score = 0;
  int i = 0;
  while (i < st->count) {
    const Item *item = &st->items[i];
    if (item->active) {
      int current = structure_score(item);
      if (best == NULL || current > best_score) {
        best = item;
        best_score = current;
      } else if (current == best_score && item->id < best->id) {
        best = item;
      }
    }
    i += 1;
  }
  *score = best_score;
  return best;
}
