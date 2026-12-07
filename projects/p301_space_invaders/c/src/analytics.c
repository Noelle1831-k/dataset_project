#include "app.h"

long long meanHp(World *w) {
  long long total = 0;
  int count = 0;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (ent->active) {
      total += ent->hp;
      count += 1;
    }
    i += 1;
  }
  if (count == 0) {
    return 0;
  }
  return total / count;
}

Entity *bestScore(World *w) {
  Entity *best = NULL;
  int i = 0;
  while (i < w->entityCount) {
    Entity *ent = &w->entities[i];
    if (!ent->active) {
      i += 1;
      continue;
    }
    if (best == NULL) {
      best = ent;
      i += 1;
      continue;
    }
    if (ent->score > best->score) {
      best = ent;
      i += 1;
      continue;
    }
    if (ent->score == best->score && strcmp(ent->eid, best->eid) < 0) {
      best = ent;
    }
    i += 1;
  }
  return best;
}

void statsReport(World *w, History *h) {
  int active = activeCount(w);
  printf("STATS tick=%lld entities=%d active=%d projectiles=%d\n", w->tick, w->entityCount, active,
         w->shotCount);
  printf("SCORE total=%lld kills=%lld losses=%lld\n", w->score, w->kills, w->losses);
  printf("KINDS player=%d alien=%d boss=%d powerup=%d\n", kindCount(w, "player"),
         kindCount(w, "alien"), kindCount(w, "boss"), kindCount(w, "powerup"));
  printf("MEAN hp=%lld\n", meanHp(w));
  Entity *champ = bestScore(w);
  if (champ == NULL) {
    printf("MAXSCORE id=- score=0\n");
  } else {
    printf("MAXSCORE id=%s score=%d\n", champ->eid, champ->score);
  }
  printf("UNDO depth=%d\n", historyDepth(h));
}

void stateReport(World *w, History *h) {
  if (!w->inited) {
    printf("ERR NOINIT\n");
    return;
  }
  printf("STATE %lld %d %d %d %lld %lld %lld %d\n", w->tick, w->entityCount, activeCount(w),
         w->shotCount, w->score, w->kills, w->losses, historyDepth(h));
}
