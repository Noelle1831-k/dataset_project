#include "app.h"

int addEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 7) {
    printf("ERR ARGS\n");
    return 1;
  }
  if (!validId(tokens[1])) {
    printf("ERR SYNTAX\n");
    return 1;
  }
  if (!validKind(tokens[2])) {
    printf("ERR ARGS\n");
    return 1;
  }
  if (worldFind(w, tokens[1]) != NULL) {
    printf("ERR DUP\n");
    return 1;
  }
  long long x = 0;
  long long y = 0;
  long long hp = 0;
  long long score = 0;
  if (!parseIntArg(tokens, ntok, 3, 0, 98, &x) || !parseIntArg(tokens, ntok, 4, 0, 98, &y)) {
    printf("ERR RANGE\n");
    return 1;
  }
  if (!parseIntArg(tokens, ntok, 5, 0, 1000000, &hp) ||
      !parseIntArg(tokens, ntok, 6, 0, 1000000, &score)) {
    printf("ERR RANGE\n");
    return 1;
  }
  if (w->entityCount >= MAX_ENTITIES) {
    printf("ERR LIMIT\n");
    return 1;
  }
  Entity *ent = &w->entities[w->entityCount];
  strncpy(ent->eid, tokens[1], 24);
  ent->eid[24] = '\0';
  strncpy(ent->kind, tokens[2], 7);
  ent->kind[7] = '\0';
  ent->x = (int)x;
  ent->y = (int)y;
  ent->hp = (int)hp;
  ent->score = (int)score;
  ent->active = 1;
  w->entityCount += 1;
  printf("OK ADD %s\n", ent->eid);
  return 0;
}

int moveEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 4) {
    printf("ERR ARGS\n");
    return 1;
  }
  if (!validId(tokens[1])) {
    printf("ERR SYNTAX\n");
    return 1;
  }
  long long dx = 0;
  long long dy = 0;
  if (!parseIntArg(tokens, ntok, 2, -50, 50, &dx) ||
      !parseIntArg(tokens, ntok, 3, -50, 50, &dy)) {
    printf("ERR RANGE\n");
    return 1;
  }
  Entity *ent = worldFind(w, tokens[1]);
  if (ent == NULL) {
    printf("ERR NOTFOUND\n");
    return 1;
  }
  if (!ent->active) {
    printf("ERR INACTIVE\n");
    return 1;
  }
  ent->x = clampX(w, ent->x + (int)dx);
  ent->y = clampY(w, ent->y + (int)dy);
  printf("OK MOVE %s %d %d\n", ent->eid, ent->x, ent->y);
  return 0;
}

int shoot(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 4) {
    printf("ERR ARGS\n");
    return 1;
  }
  if (!validId(tokens[1])) {
    printf("ERR SYNTAX\n");
    return 1;
  }
  long long power = 0;
  long long dy = 0;
  if (!parseIntArg(tokens, ntok, 2, 1, 1000, &power) ||
      !parseIntArg(tokens, ntok, 3, -10, 10, &dy)) {
    printf("ERR RANGE\n");
    return 1;
  }
  if (dy == 0) {
    printf("ERR ARGS\n");
    return 1;
  }
  Entity *ent = worldFind(w, tokens[1]);
  if (ent == NULL) {
    printf("ERR NOTFOUND\n");
    return 1;
  }
  if (!ent->active) {
    printf("ERR INACTIVE\n");
    return 1;
  }
  if (w->shotCount >= MAX_PROJECTILES) {
    printf("ERR LIMIT\n");
    return 1;
  }
  Shot *shot = &w->shots[w->shotCount];
  shot->pid = w->nextPid;
  strncpy(shot->owner, ent->eid, 24);
  shot->owner[24] = '\0';
  shot->x = ent->x;
  shot->y = ent->y;
  shot->dy = (int)dy;
  shot->power = (int)power;
  w->shotCount += 1;
  w->nextPid += 1;
  printf("OK SHOOT %d\n", shot->pid);
  return 0;
}

Entity *pickTarget(World *w, Shot *shot) {
  Entity *best = NULL;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && strcmp(ent->kind, "player") != 0) {
      if (ent->x == shot->x && ent->y == shot->y) {
        if (best == NULL || strcmp(ent->eid, best->eid) < 0) {
          best = ent;
        }
      }
    }
    i += 1;
  }
  return best;
}

void resolveStep(World *w) {
  Shot survivors[MAX_PROJECTILES];
  int keep = 0;
  int i = 0;
  while (i < w->shotCount) {
    Shot shot = w->shots[i];
    shot.y = shot.y + shot.dy;
    i += 1;
    if (shot.y < 0 || shot.y >= w->height) {
      continue;
    }
    Entity *target = pickTarget(w, &shot);
    if (target == NULL) {
      survivors[keep] = shot;
      keep += 1;
      continue;
    }
    target->hp = target->hp - shot.power;
    if (target->hp <= 0) {
      target->hp = 0;
      target->active = 0;
      w->score = w->score + target->score;
      w->kills = w->kills + 1;
    }
  }
  w->shotCount = keep;
  for (i = 0; i < keep; i += 1) {
    w->shots[i] = survivors[i];
  }
  i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active && strcmp(ent->kind, "alien") == 0 && ent->y >= w->height - 1) {
      ent->active = 0;
      w->losses = w->losses + 1;
    }
    i += 1;
  }
}

int stepCommand(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok) {
  if (ntok != 2) {
    printf("ERR ARGS\n");
    return 1;
  }
  long long n = 0;
  if (!parseIntArg(tokens, ntok, 1, 1, 50, &n)) {
    printf("ERR RANGE\n");
    return 1;
  }
  long long i = 0;
  while (i < n) {
    w->tick = w->tick + 1;
    resolveStep(w);
    i += 1;
  }
  printf("OK STEP %lld\n", w->tick);
  return 0;
}
