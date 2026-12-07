#include "app.h"

void cmd_stats(const Store *state, char fields[][FIELD_MAX], int nfields) {
  if (nfields > 2) {
    printf("ERR ARG\n");
    return;
  }
  int filtered = 0;
  const char *team = "";
  if (nfields == 2) {
    if (!valid_ident(fields[1])) {
      printf("ERR ARG\n");
      return;
    }
    filtered = 1;
    team = fields[1];
  }
  int ids[MAX_PLAYERS];
  int count = player_ids(state, filtered, team, ids, MAX_PLAYERS);
  int scores[MAX_PLAYERS * MAX_RECORDS];
  int records = 0;
  int total_points = 0;
  int total_minutes = 0;
  int total_assists = 0;
  for (int i = 0; i < count; i++) {
    for (int j = 0; j < state->nplayers; j++) {
      const Player *player = &state->players[j];
      if (player->id != ids[i]) {
        continue;
      }
      for (int r = 0; r < player->nrecs; r++) {
        const Record *rec = &player->recs[r];
        scores[records] = rec->points;
        records++;
        total_points += rec->points;
        total_minutes += rec->minutes;
        total_assists += rec->assists;
      }
      break;
    }
  }
  int mean = 0;
  int median = 0;
  int high = 0;
  int low = 0;
  if (records > 0) {
    mean = total_points / records;
    for (int i = 1; i < records; i++) {
      int key = scores[i];
      int j = i - 1;
      while (j >= 0 && scores[j] > key) {
        scores[j + 1] = scores[j];
        j--;
      }
      scores[j + 1] = key;
    }
    median = scores[(records - 1) / 2];
    high = scores[records - 1];
    low = scores[0];
  }
  printf("STATS %d %d %d %d %d %d %d %d %d\n", count, records, total_points,
         total_minutes, total_assists, mean, median, high, low);
}
