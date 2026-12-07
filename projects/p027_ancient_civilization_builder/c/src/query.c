#include "app.h"

int structure_score(const Item *item) {
  int extra = 0;
  if (item->kind == KIND_TEMPLE) {
    extra = 50;
  } else if (item->kind == KIND_MARKET) {
    extra = 20;
  }
  return item->level * 100 + item->workers * 3 + extra;
}

static void copy_visible(const State *st, int include_all, Item *buffer, int *count) {
  int total = 0;
  int i = 0;
  while (i < st->count) {
    if (include_all || st->items[i].active) {
      buffer[total] = st->items[i];
      total += 1;
    }
    i += 1;
  }
  *count = total;
}

static void sort_by_id(Item *buffer, int count) {
  int i = 1;
  while (i < count) {
    Item key = buffer[i];
    int j = i - 1;
    while (j >= 0 && buffer[j].id > key.id) {
      buffer[j + 1] = buffer[j];
      j -= 1;
    }
    buffer[j + 1] = key;
    i += 1;
  }
}

void print_list(const State *st, int include_all) {
  static Item buffer[MAX_ITEMS];
  int count = 0;
  copy_visible(st, include_all, buffer, &count);
  sort_by_id(buffer, count);
  int i = 0;
  while (i < count) {
    int flag = buffer[i].active ? 1 : 0;
    printf("%d %s %d %d %d\n", buffer[i].id, kind_name(buffer[i].kind),
           buffer[i].level, buffer[i].workers, flag);
    i += 1;
  }
  printf("END %d\n", count);
}
