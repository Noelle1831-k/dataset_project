#include "app.h"

Aggregate analytics_aggregate(Battlefield *bf) {
  Aggregate agg;
  memset(&agg, 0, sizeof(agg));
  Unit live[MAX_UNITS];
  int total = bf_live(bf, live);
  for (int i = 0; i < total; i += 1) {
    agg.alive += 1;
    agg.hp_total += live[i].hp;
    agg.atk_total += live[i].atk;
  }
  agg.allies = count_side(bf, 0);
  agg.enemies = count_side(bf, 1);
  if (agg.alive > 0) {
    agg.hp_avg = agg.hp_total / agg.alive;
    agg.atk_avg = agg.atk_total / agg.alive;
  }
  agg.kills = bf->kills;
  agg.tick = bf->tick;
  return agg;
}

void analytics_stats(Battlefield *bf) {
  Aggregate agg = analytics_aggregate(bf);
  Unit live[MAX_UNITS];
  int total = bf_live(bf, live);
  int inf = 0;
  int cav = 0;
  int art = 0;
  for (int i = 0; i < total; i += 1) {
    if (live[i].kind == 0) {
      inf += 1;
    } else if (live[i].kind == 1) {
      cav += 1;
    } else if (live[i].kind == 2) {
      art += 1;
    }
  }
  printf("STATS alive=%d allies=%d enemies=%d hp_total=%d hp_avg=%d\n",
         agg.alive, agg.allies, agg.enemies, agg.hp_total, agg.hp_avg);
  printf("KINDS inf=%d cav=%d art=%d kills=%d tick=%d\n", inf, cav, art,
         agg.kills, agg.tick);
  printf("END 2\n");
}
