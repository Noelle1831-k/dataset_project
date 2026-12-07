#include "app.h"

long long score_of(const Task *task) {
  return task->prio * 10 + task->dur / 30;
}

static int compare_score(const void *left, const void *right) {
  const Task *a = (const Task *)left;
  const Task *b = (const Task *)right;
  long long sa = score_of(a);
  long long sb = score_of(b);
  if (sa != sb) {
    return sa > sb ? -1 : 1;
  }
  if (a->dur != b->dur) {
    return a->dur > b->dur ? -1 : 1;
  }
  return strcmp(a->id, b->id);
}

static int compare_plan(const void *left, const void *right) {
  const Task *a = (const Task *)left;
  const Task *b = (const Task *)right;
  long long ea = a->start + a->dur;
  long long eb = b->start + b->dur;
  if (ea != eb) {
    return ea < eb ? -1 : 1;
  }
  if (a->start != b->start) {
    return a->start < b->start ? -1 : 1;
  }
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

int rank_top(Store *store, char **args, int argc) {
  if (argc < 1 || argc > 2) {
    set_error("E_ARG");
    return 0;
  }
  int ok = 0;
  long long limit = parse_integer(args[0], &ok);
  if (!ok || limit < 0) {
    if (ok) {
      set_error("E_DOMAIN");
    }
    return 0;
  }
  long long day = -1;
  if (argc == 2) {
    day = parse_integer(args[1], &ok);
    if (!ok || !check_day(day)) {
      return 0;
    }
  }
  static Task pool[MAX_TASKS];
  int count = 0;
  int index = 0;
  while (index < store->count) {
    if (day >= 0 && store->items[index].day != day) {
      index += 1;
      continue;
    }
    pool[count] = store->items[index];
    count += 1;
    index += 1;
  }
  qsort(pool, (size_t)count, sizeof(Task), compare_score);
  long long emitted = 0;
  long long position = 1;
  while (emitted < limit && emitted < count) {
    printf("K %lld %s %lld\n", position, pool[emitted].id, score_of(&pool[emitted]));
    position += 1;
    emitted += 1;
  }
  printf("N %lld\n", emitted);
  return 1;
}

int plan_day(Store *store, char **args, int argc) {
  if (argc != 1) {
    set_error("E_ARG");
    return 0;
  }
  int ok = 0;
  long long day = parse_integer(args[0], &ok);
  if (!ok || !check_day(day)) {
    return 0;
  }
  static Task candidates[MAX_TASKS];
  static Task chosen[MAX_TASKS];
  int count = store_day_sorted(store, day, candidates);
  int selectable = 0;
  int index = 0;
  while (index < count) {
    if (candidates[index].done) {
      index += 1;
      continue;
    }
    candidates[selectable] = candidates[index];
    selectable += 1;
    index += 1;
  }
  qsort(candidates, (size_t)selectable, sizeof(Task), compare_plan);
  int kept = 0;
  long long last_end = -1;
  index = 0;
  while (index < selectable) {
    if (candidates[index].start < last_end) {
      index += 1;
      continue;
    }
    chosen[kept] = candidates[index];
    last_end = candidates[index].start + candidates[index].dur;
    kept += 1;
    index += 1;
  }
  qsort(chosen, (size_t)kept, sizeof(Task), compare_slot);
  long long total = 0;
  index = 0;
  while (index < kept) {
    printf("G %s %lld %lld\n", chosen[index].id, chosen[index].start,
           chosen[index].start + chosen[index].dur);
    total += chosen[index].dur;
    index += 1;
  }
  printf("P %d %lld\n", kept, total);
  return 1;
}
