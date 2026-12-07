#include "app.h"

const int COST_GOLD[3] = {20, 35, 30};
const int COST_FAITH[3] = {0, 10, 0};

void reset_state(State *st, long long gold, long long food, long long faith) {
  st->init = 1;
  st->turn = 0;
  st->gold = gold;
  st->food = food;
  st->faith = faith;
  st->famine = 0;
  st->next_id = 1;
  st->count = 0;
  st->hist_count = 0;
}

Item *find_item(State *st, int id) {
  int i = 0;
  while (i < st->count) {
    if (st->items[i].id == id) {
      return &st->items[i];
    }
    i += 1;
  }
  return NULL;
}

Item *add_item(State *st, int kind, int workers) {
  if (st->count >= MAX_ITEMS) {
    return NULL;
  }
  Item *item = &st->items[st->count];
  item->id = st->next_id;
  item->kind = kind;
  item->level = 1;
  item->workers = workers;
  item->active = 1;
  st->next_id = st->next_id + 1;
  st->count = st->count + 1;
  return item;
}

long long total_workers(const State *st) {
  long long total = 0;
  int i = 0;
  while (i < st->count) {
    if (st->items[i].active) {
      total += st->items[i].workers;
    }
    i += 1;
  }
  return total;
}

long long clamp_value(long long value) {
  if (value > MAX_RESOURCE) {
    return MAX_RESOURCE;
  }
  if (value < 0) {
    return 0;
  }
  return value;
}
