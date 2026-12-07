#include "app.h"

void cmd_show(const Store *state, char fields[][FIELD_MAX], int nfields) {
  if (nfields != 2) {
    printf("ERR ARG\n");
    return;
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, &pid)) {
    printf("ERR ARG\n");
    return;
  }
  const Player *player = NULL;
  for (int i = 0; i < state->nplayers; i++) {
    if (state->players[i].id == pid) {
      player = &state->players[i];
    }
  }
  if (player == NULL) {
    printf("ERR NO_ID\n");
    return;
  }
  Record sorted[MAX_RECORDS];
  int n = player->nrecs;
  for (int i = 0; i < n; i++) {
    sorted[i] = player->recs[i];
  }
  for (int i = 1; i < n; i++) {
    Record key = sorted[i];
    int j = i - 1;
    while (j >= 0 && sorted[j].match > key.match) {
      sorted[j + 1] = sorted[j];
      j--;
    }
    sorted[j + 1] = key;
  }
  printf("PLAYER %d %s %s %s\n", pid, player->name, player->team, player->role);
  for (int i = 0; i < n; i++) {
    printf("REC %d %d %d %d\n", sorted[i].match, sorted[i].points,
           sorted[i].minutes, sorted[i].assists);
  }
}

void cmd_list(const Store *state, char fields[][FIELD_MAX], int nfields) {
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
  printf("LIST %d\n", count);
  for (int i = 0; i < count; i++) {
    for (int j = 0; j < state->nplayers; j++) {
      const Player *player = &state->players[j];
      if (player->id != ids[i]) {
        continue;
      }
      printf("P %d %s %s %s\n", player->id, player->name, player->team, player->role);
      break;
    }
  }
}
