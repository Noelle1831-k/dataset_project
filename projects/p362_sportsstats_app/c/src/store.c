#include "app.h"

void store_init(Store *state) {
  state->nplayers = 0;
}

Player *find_player(Store *state, int pid) {
  for (int i = 0; i < state->nplayers; i++) {
    if (state->players[i].id == pid) {
      return &state->players[i];
    }
  }
  return NULL;
}

const char *add_error(Store *state, int pid) {
  if (find_player(state, pid) != NULL) {
    return "ERR DUP_ID";
  }
  if (state->nplayers >= MAX_PLAYERS) {
    return "ERR CAPACITY";
  }
  return NULL;
}

void add_player(Store *state, int pid, const char *name, const char *team,
                const char *role) {
  Player *slot = &state->players[state->nplayers];
  slot->id = pid;
  snprintf(slot->name, sizeof(slot->name), "%s", name);
  snprintf(slot->team, sizeof(slot->team), "%s", team);
  snprintf(slot->role, sizeof(slot->role), "%s", role);
  slot->nrecs = 0;
  state->nplayers++;
}

int remove_player(Store *state, int pid) {
  for (int i = 0; i < state->nplayers; i++) {
    if (state->players[i].id != pid) {
      continue;
    }
    for (int j = i + 1; j < state->nplayers; j++) {
      state->players[j - 1] = state->players[j];
    }
    state->nplayers--;
    return 1;
  }
  return 0;
}

const char *record_error(Store *state, int pid, int mid) {
  Player *player = find_player(state, pid);
  if (player == NULL) {
    return "ERR NO_ID";
  }
  for (int i = 0; i < player->nrecs; i++) {
    if (player->recs[i].match == mid) {
      return NULL;
    }
  }
  if (player->nrecs >= MAX_RECORDS) {
    return "ERR CAPACITY";
  }
  return NULL;
}

void put_record(Store *state, int pid, int mid, int points, int minutes, int assists) {
  Player *player = find_player(state, pid);
  if (player == NULL) {
    return;
  }
  for (int i = 0; i < player->nrecs; i++) {
    if (player->recs[i].match != mid) {
      continue;
    }
    player->recs[i].points = points;
    player->recs[i].minutes = minutes;
    player->recs[i].assists = assists;
    return;
  }
  Record *slot = &player->recs[player->nrecs];
  slot->match = mid;
  slot->points = points;
  slot->minutes = minutes;
  slot->assists = assists;
  player->nrecs++;
}

int player_ids(const Store *state, int filtered, const char *team, int *ids, int max_ids) {
  int count = 0;
  for (int i = 0; i < state->nplayers; i++) {
    const Player *player = &state->players[i];
    if (filtered && strcmp(player->team, team) != 0) {
      continue;
    }
    if (count < max_ids) {
      ids[count] = player->id;
    }
    count++;
  }
  for (int i = 1; i < count; i++) {
    int key = ids[i];
    int j = i - 1;
    while (j >= 0 && ids[j] > key) {
      ids[j + 1] = ids[j];
      j--;
    }
    ids[j + 1] = key;
  }
  return count;
}
