#include "app.h"

int better(Entity *a, Entity *b) {
  if (a->score != b->score) {
    return a->score > b->score;
  }
  if (a->hp != b->hp) {
    return a->hp > b->hp;
  }
  return strcmp(a->eid, b->eid) < 0;
}

void selectionSort(Entity **rows, int n) {
  int i = 0;
  while (i < n - 1) {
    int best = i;
    int j = i + 1;
    while (j < n) {
      if (better(rows[j], rows[best])) {
        best = j;
      }
      j += 1;
    }
    if (best != i) {
      Entity *tmp = rows[i];
      rows[i] = rows[best];
      rows[best] = tmp;
    }
    i += 1;
  }
}

void rankCommand(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 2) {
    printf("ERR ARGS\n");
    return;
  }
  long long k = 0;
  if (!parseIntArg(tokens, ntok, 1, 1, 100, &k)) {
    printf("ERR RANGE\n");
    return;
  }
  Entity *rows[MAX_ENTITIES];
  int count = 0;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && strcmp(ent->kind, "player") != 0) {
      rows[count] = ent;
      count += 1;
    }
    i += 1;
  }
  selectionSort(rows, count);
  long long take = k;
  if (take > (long long)count) {
    take = (long long)count;
  }
  printf("RANK %lld\n", take);
  long long pos = 1;
  i = 0;
  while (i < count) {
    if (pos > take) {
      break;
    }
    printf("TOP %lld %s %d %d %d\n", pos, rows[i]->eid, rows[i]->score, rows[i]->hp, rows[i]->y);
    pos += 1;
    i += 1;
  }
}
