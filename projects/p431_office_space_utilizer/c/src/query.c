#include "app.h"

void query_aggregate(const Room *rooms, int count, int *occupancy, int *capacity, int *bps) {
  int occ = 0;
  int cap = 0;
  for (int i = 0; i < count; i += 1) {
    occ += rooms[i].occupancy;
    cap += rooms[i].capacity;
  }
  *occupancy = occ;
  *capacity = cap;
  if (cap > 0) {
    *bps = (occ * 10000) / cap;
  } else {
    *bps = 0;
  }
}

int query_collect_zone(const Store *store, const char *zone, Room *out, int limit) {
  if (!valid_name(zone)) {
    return 0;
  }
  int picked = 0;
  for (int i = 0; i < store->count; i += 1) {
    if (strcmp(store->rooms[i].zone, zone) == 0) {
      if (picked < limit) {
        out[picked] = store->rooms[i];
        picked += 1;
      }
    }
  }
  qsort(out, (size_t)picked, sizeof(Room), compare_room_id);
  return picked;
}

void query_util(const Store *store, char tokens[][MAX_TOKEN], int count) {
  Room pool[MAX_ROOMS];
  int used = 0;
  char scope[MAX_NAME + 1];
  snprintf(scope, sizeof(scope), "ALL");
  if (count == 2) {
    if (!valid_name(tokens[1])) {
      printf("%s\n", ERR_NOTFOUND);
      return;
    }
    used = query_collect_zone(store, tokens[1], pool, MAX_ROOMS);
    if (used == 0) {
      printf("%s\n", ERR_NOTFOUND);
      return;
    }
    snprintf(scope, sizeof(scope), "%s", tokens[1]);
  } else if (count != 1) {
    printf("%s\n", ERR_ARG);
    return;
  } else {
    used = store_copy_rooms(store, pool, MAX_ROOMS);
  }
  int occ = 0;
  int cap = 0;
  int bps = 0;
  query_aggregate(pool, used, &occ, &cap, &bps);
  printf("UTIL %s %d %d %d\n", scope, occ, cap, bps);
}

void query_over(const Store *store, char tokens[][MAX_TOKEN], int count) {
  if (count != 2) {
    printf("%s\n", ERR_ARG);
    return;
  }
  int limit = 0;
  if (!parse_int(tokens[1], 0, 10000, &limit)) {
    printf("%s\n", ERR_RANGE);
    return;
  }
  Room hits[MAX_ROOMS];
  int found = 0;
  for (int i = 0; i < store->count; i += 1) {
    if (room_bps(&store->rooms[i]) >= limit) {
      hits[found] = store->rooms[i];
      found += 1;
    }
  }
  qsort(hits, (size_t)found, sizeof(Room), compare_room_score);
  printf("OVER %d\n", found);
  for (int i = 0; i < found; i += 1) {
    printf("%s %d\n", hits[i].id, room_bps(&hits[i]));
  }
}

void query_zone(const Store *store, char tokens[][MAX_TOKEN], int count) {
  if (count != 2) {
    printf("%s\n", ERR_ARG);
    return;
  }
  Room pool[MAX_ROOMS];
  int found = query_collect_zone(store, tokens[1], pool, MAX_ROOMS);
  if (found == 0) {
    printf("%s\n", ERR_NOTFOUND);
    return;
  }
  printf("ZONE %s %d\n", tokens[1], found);
  for (int i = 0; i < found; i += 1) {
    printf("%s %d %d\n", pool[i].id, pool[i].capacity, pool[i].occupancy);
  }
}
