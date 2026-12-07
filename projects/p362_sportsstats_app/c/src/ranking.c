#include "app.h"

void player_totals(const Player *player, Totals *totals) {
  totals->points = 0;
  totals->minutes = 0;
  totals->assists = 0;
  for (int i = 0; i < player->nrecs; i++) {
    totals->points += player->recs[i].points;
    totals->minutes += player->recs[i].minutes;
    totals->assists += player->recs[i].assists;
  }
  totals->eff = totals->points * 2 + totals->assists * 3 + totals->minutes / 10;
}

static int metric_value(const Totals *totals, const char *metric) {
  if (strcmp(metric, "minutes") == 0) {
    return totals->minutes;
  }
  if (strcmp(metric, "assists") == 0) {
    return totals->assists;
  }
  if (strcmp(metric, "eff") == 0) {
    return totals->eff;
  }
  return totals->points;
}

void cmd_rank(const Store *state, char fields[][FIELD_MAX], int nfields) {
  if (nfields != 3) {
    printf("ERR ARG\n");
    return;
  }
  const char *metric = fields[1];
  if (strcmp(metric, "points") != 0 && strcmp(metric, "minutes") != 0 &&
      strcmp(metric, "assists") != 0 && strcmp(metric, "eff") != 0) {
    printf("ERR METRIC\n");
    return;
  }
  int k = 0;
  if (!parse_int(fields[2], 1, 100000, &k)) {
    printf("ERR ARG\n");
    return;
  }
  int ids[MAX_PLAYERS];
  int count = player_ids(state, 0, "", ids, MAX_PLAYERS);
  int vals[MAX_PLAYERS];
  int pids[MAX_PLAYERS];
  for (int i = 0; i < count; i++) {
    Totals totals;
    player_totals(&state->players[0], &totals);
    for (int j = 0; j < state->nplayers; j++) {
      if (state->players[j].id == ids[i]) {
        player_totals(&state->players[j], &totals);
        break;
      }
    }
    vals[i] = metric_value(&totals, metric);
    pids[i] = ids[i];
  }
  for (int i = 1; i < count; i++) {
    int vkey = vals[i];
    int pkey = pids[i];
    int j = i - 1;
    while (j >= 0) {
      if (vals[j] < vkey) {
        vals[j + 1] = vals[j];
        pids[j + 1] = pids[j];
      } else if (vals[j] == vkey && pids[j] > pkey) {
        vals[j + 1] = vals[j];
        pids[j + 1] = pids[j];
      } else {
        break;
      }
      j--;
    }
    vals[j + 1] = vkey;
    pids[j + 1] = pkey;
  }
  int shown = k;
  if (shown > count) {
    shown = count;
  }
  printf("RANK %d\n", shown);
  for (int pos = 0; pos < shown; pos++) {
    printf("R %d %d %d\n", pos + 1, pids[pos], vals[pos]);
  }
}
