#include "app.h"

int score_of(const Unit *unit) {
  int base = unit->hp * 10 + unit->atk * 3 + unit->mov * 2;
  if (unit->active != 0) {
    base += 5;
  }
  return base;
}

int compare_units(const Unit *first, const Unit *second) {
  int sa = score_of(first);
  int sb = score_of(second);
  if (sa > sb) {
    return 1;
  }
  if (sa < sb) {
    return 0;
  }
  if (strcmp(first->uid, second->uid) < 0) {
    return 1;
  }
  return 0;
}

void rank_units(Battlefield *bf, const Tokens *tokens) {
  if (tokens->count != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long n = 0;
  if (!parse_uint(tokens->items[1], &n)) {
    printf("ERR ARGS\n");
    return;
  }
  if (n > 1000) {
    printf("ERR RANGE\n");
    return;
  }
  Unit live[MAX_UNITS];
  int total = bf_live(bf, live);
  for (int i = 1; i < total; i += 1) {
    Unit key = live[i];
    int j = i - 1;
    while (j >= 0 && compare_units(&key, &live[j])) {
      live[j + 1] = live[j];
      j -= 1;
    }
    live[j + 1] = key;
  }
  int limit = (int)n;
  if (limit > total) {
    limit = total;
  }
  for (int i = 0; i < limit; i += 1) {
    printf("R %d %s %d\n", i + 1, live[i].uid, score_of(&live[i]));
  }
  printf("END %d\n", limit);
}
