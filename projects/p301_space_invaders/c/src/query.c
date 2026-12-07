#include "app.h"

void queryEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 2) {
    printf("ERR ARGS\n");
    return;
  }
  if (!validId(tokens[1])) {
    printf("ERR SYNTAX\n");
    return;
  }
  Entity *ent = worldFind(w, tokens[1]);
  if (ent == NULL) {
    printf("ERR NOTFOUND\n");
    return;
  }
  printf("ENTITY %s %s %d %d %d %d %d\n", ent->eid, ent->kind, ent->x, ent->y, ent->hp, ent->score,
         ent->active);
}

void sortIds(Entity **rows, int n) {
  int i = 1;
  while (i < n) {
    Entity *key = rows[i];
    int j = i - 1;
    while (j >= 0 && strcmp(rows[j]->eid, key->eid) > 0) {
      rows[j + 1] = rows[j];
      j -= 1;
    }
    rows[j + 1] = key;
    i += 1;
  }
}

void queryKind(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 3) {
    printf("ERR ARGS\n");
    return;
  }
  if (!validKind(tokens[2])) {
    printf("ERR ARGS\n");
    return;
  }
  Entity *rows[MAX_ENTITIES];
  int count = 0;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && strcmp(ent->kind, tokens[2]) == 0) {
      rows[count] = ent;
      count += 1;
    }
    i += 1;
  }
  sortIds(rows, count);
  printf("LIST %s %d\n", tokens[2], count);
  i = 0;
  while (i < count) {
    printf("ROW %s %d %d %d %d\n", rows[i]->eid, rows[i]->x, rows[i]->y, rows[i]->hp, rows[i]->score);
    i += 1;
  }
}

int inBox(Entity *ent, int x0, int y0, int x1, int y1) {
  if (ent->x < x0 || ent->x > x1) {
    return 0;
  }
  if (ent->y < y0 || ent->y > y1) {
    return 0;
  }
  return 1;
}

void queryRange(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 6) {
    printf("ERR ARGS\n");
    return;
  }
  long long x0 = 0;
  long long y0 = 0;
  long long x1 = 0;
  long long y1 = 0;
  int okx = parseIntArg(tokens, ntok, 2, 0, 98, &x0);
  int oky = parseIntArg(tokens, ntok, 3, 0, 98, &y0);
  int okx2 = parseIntArg(tokens, ntok, 4, 0, 98, &x1);
  int oky2 = parseIntArg(tokens, ntok, 5, 0, 98, &y1);
  if (!(okx && oky && okx2 && oky2)) {
    printf("ERR RANGE\n");
    return;
  }
  if (x0 > x1 || y0 > y1) {
    printf("ERR ARGS\n");
    return;
  }
  Entity *rows[MAX_ENTITIES];
  int count = 0;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && inBox(ent, (int)x0, (int)y0, (int)x1, (int)y1)) {
      rows[count] = ent;
      count += 1;
    }
    i += 1;
  }
  sortIds(rows, count);
  printf("BOX %lld %lld %lld %lld %d\n", x0, y0, x1, y1, count);
  i = 0;
  while (i < count) {
    printf("ROW %s %s %d %d %d\n", rows[i]->eid, rows[i]->kind, rows[i]->x, rows[i]->y, rows[i]->hp);
    i += 1;
  }
}

void queryAll(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  (void)tokens;
  if (ntok != 2) {
    printf("ERR ARGS\n");
    return;
  }
  Entity *rows[MAX_ENTITIES];
  int count = 0;
  int i = 0;
  while (i < w->entityCount) {
    if (w->entities[i].active) {
      rows[count] = &w->entities[i];
      count += 1;
    }
    i += 1;
  }
  sortIds(rows, count);
  printf("ALL %d\n", count);
  i = 0;
  while (i < count) {
    printf("ROW %s %s %d %d\n", rows[i]->eid, rows[i]->kind, rows[i]->hp, rows[i]->score);
    i += 1;
  }
}

void dispatchQuery(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok < 2) {
    printf("ERR ARGS\n");
    return;
  }
  if (strcmp(tokens[1], "kind") == 0) {
    queryKind(w, tokens, ntok);
    return;
  }
  if (strcmp(tokens[1], "range") == 0) {
    queryRange(w, tokens, ntok);
    return;
  }
  if (strcmp(tokens[1], "all") == 0) {
    queryAll(w, tokens, ntok);
    return;
  }
  queryEntity(w, tokens, ntok);
}
