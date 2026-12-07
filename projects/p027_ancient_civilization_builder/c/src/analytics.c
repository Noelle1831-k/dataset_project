#include "app.h"

static void totals_of(const State *st, long long *built, long long *active,
                      long long *level_sum, long long *workers) {
  *built = st->count;
  *active = 0;
  *level_sum = 0;
  *workers = 0;
  int i = 0;
  while (i < st->count) {
    if (st->items[i].active) {
      *active += 1;
      *level_sum += st->items[i].level;
      *workers += st->items[i].workers;
    }
    i += 1;
  }
}

void print_stats(const State *st) {
  long long built = 0;
  long long active = 0;
  long long level_sum = 0;
  long long workers = 0;
  totals_of(st, &built, &active, &level_sum, &workers);
  printf("TURN %lld\n", st->turn);
  printf("GOLD %lld\n", st->gold);
  printf("FOOD %lld\n", st->food);
  printf("FAITH %lld\n", st->faith);
  printf("BUILT %lld\n", built);
  printf("ACTIVE %lld\n", active);
  printf("LEVELSUM %lld\n", level_sum);
  printf("WORKERS %lld\n", workers);
  int score = 0;
  const Item *best = best_structure(st, &score);
  if (best == NULL) {
    printf("TOP -1 0\n");
  } else {
    printf("TOP %d %d\n", best->id, score);
  }
  printf("FAMINE %d\n", st->famine);
  printf("END\n");
}
