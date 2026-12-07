#include "app.h"

void mutation_add(Store *store, History *history, char tokens[][MAX_TOKEN], int count) {
  Room room;
  const char *err = NULL;
  if (!parse_room_args(tokens, count, &room, &err)) {
    printf("%s\n", err);
    return;
  }
  if (store_size(store) >= MAX_ROOMS) {
    printf("%s\n", ERR_FULL);
    return;
  }
  if (!store_insert(store, &room)) {
    printf("%s\n", ERR_DUP);
    return;
  }
  Room snap;
  if (store_snapshot(store, room.id, &snap)) {
    history_push(history, "add", &snap, 0);
  }
  printf("OK ADD %s\n", room.id);
}

void mutation_occ(Store *store, History *history, char tokens[][MAX_TOKEN], int count) {
  char id[MAX_NAME + 1];
  int occupants = 0;
  const char *err = NULL;
  if (!parse_occ_args(tokens, count, id, &occupants, &err)) {
    printf("%s\n", err);
    return;
  }
  Room *room = store_get(store, id);
  if (room == NULL) {
    printf("%s\n", ERR_NOTFOUND);
    return;
  }
  if (occupants > room->capacity) {
    printf("%s\n", ERR_CAP);
    return;
  }
  int previous = room->occupancy;
  if (previous != occupants) {
    Room snap;
    if (store_snapshot(store, id, &snap)) {
      history_push(history, "occ", &snap, previous);
    }
    room->occupancy = occupants;
  }
  printf("OK OCC %s %d\n", id, occupants);
}

void mutation_del(Store *store, History *history, char tokens[][MAX_TOKEN], int count) {
  char id[MAX_NAME + 1];
  const char *err = NULL;
  if (!parse_id_args(tokens, count, 2, id, &err)) {
    printf("%s\n", err);
    return;
  }
  Room *room = store_get(store, id);
  if (room == NULL) {
    printf("%s\n", ERR_NOTFOUND);
    return;
  }
  Room snap;
  if (store_snapshot(store, id, &snap)) {
    history_push(history, "del", &snap, room->occupancy);
  }
  store_drop(store, id);
  printf("OK DEL %s\n", id);
}
