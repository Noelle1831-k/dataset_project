#include "app.h"

int metric_value(const Creature *creature, int metric) {
  if (metric == 0) {
    return creature->power;
  } else if (metric == 1) {
    return creature->agility;
  } else if (metric == 2) {
    return creature->charm;
  } else if (metric == 3) {
    return creature->cost;
  }
  return creature->total;
}

static bool comes_before(const Creature *left, const Creature *right,
                         int metric) {
  int a = metric_value(left, metric);
  int b = metric_value(right, metric);
  if (a != b) {
    return a > b;
  }
  return strcmp(left->cid, right->cid) < 0;
}

void cmd_top(World *world, const TokenList *toks) {
  Creature rows[MAX_ITEMS];
  long long k = 0;
  if (toks->count != 3) {
    printf("ERR ARGS\n");
    return;
  }
  if (!parse_uint(toks->tokens[1], &k)) {
    printf("ERR INT\n");
    return;
  }
  if (!in_range(k, 1, 1000)) {
    printf("ERR RANGE\n");
    return;
  }
  int metric = metric_index(toks->tokens[2]);
  if (metric < 0) {
    printf("ERR DOMAIN\n");
    return;
  }
  int n = world_snapshot(world, rows);
  for (int i = 1; i < n; ++i) {
    Creature key = rows[i];
    int j = i - 1;
    while (j >= 0 && !comes_before(&rows[j], &key, metric)) {
      rows[j + 1] = rows[j];
      j -= 1;
    }
    rows[j + 1] = key;
  }
  int limit = (int)k;
  if (limit > n) {
    limit = n;
  }
  printf("TOP %d\n", limit);
  for (int i = 0; i < limit; ++i) {
    printf("%s %d %s\n", rows[i].cid, metric_value(&rows[i], metric),
           rows[i].name);
  }
}
