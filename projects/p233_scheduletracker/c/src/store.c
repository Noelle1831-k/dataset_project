#include "app.h"

static int compare_id(const void *left, const void *right) {
  const Task *a = (const Task *)left;
  const Task *b = (const Task *)right;
  return strcmp(a->id, b->id);
}

static int compare_slot(const void *left, const void *right) {
  const Task *a = (const Task *)left;
  const Task *b = (const Task *)right;
  if (a->start != b->start) {
    return a->start < b->start ? -1 : 1;
  }
  return strcmp(a->id, b->id);
}

void store_init(Store *store) {
  store->count = 0;
}

Task *store_find(Store *store, const char *task_id) {
  int index = 0;
  while (index < store->count) {
    if (strcmp(store->items[index].id, task_id) == 0) {
      return &store->items[index];
    }
    index += 1;
  }
  return NULL;
}

int store_add(Store *store, const Task *task) {
  if (store->count >= MAX_TASKS) {
    set_error("E_DOMAIN");
    return 0;
  }
  store->items[store->count] = *task;
  store->count += 1;
  return 1;
}

int store_remove(Store *store, const char *task_id) {
  int index = 0;
  while (index < store->count) {
    if (strcmp(store->items[index].id, task_id) == 0) {
      int move = index + 1;
      while (move < store->count) {
        store->items[move - 1] = store->items[move];
        move += 1;
      }
      store->count -= 1;
      return 1;
    }
    index += 1;
  }
  return 0;
}

int store_size(const Store *store) {
  return store->count;
}

int store_all_sorted(const Store *store, Task *out) {
  int index = 0;
  while (index < store->count) {
    out[index] = store->items[index];
    index += 1;
  }
  qsort(out, (size_t)store->count, sizeof(Task), compare_id);
  return store->count;
}

int store_day_sorted(const Store *store, long long day, Task *out) {
  int count = 0;
  int index = 0;
  while (index < store->count) {
    if (store->items[index].day == day) {
      out[count] = store->items[index];
      count += 1;
    }
    index += 1;
  }
  qsort(out, (size_t)count, sizeof(Task), compare_slot);
  return count;
}
