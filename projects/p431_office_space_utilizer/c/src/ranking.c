#include "app.h"

void rank_command(const Store *store, char tokens[][MAX_TOKEN], int count) {
  if (count != 2) {
    printf("%s\n", ERR_ARG);
    return;
  }
  int limit = 0;
  if (!parse_int(tokens[1], 1, 1000, &limit)) {
    printf("%s\n", ERR_RANGE);
    return;
  }
  Room pool[MAX_ROOMS];
  int total = store_copy_rooms(store, pool, MAX_ROOMS);
  qsort(pool, (size_t)total, sizeof(Room), compare_room_score);
  int shown = total < limit ? total : limit;
  printf("RANK %d\n", shown);
  for (int i = 0; i < shown; i += 1) {
    Room *room = &pool[i];
    printf("%d %s %s %d\n", i + 1, room->id, room->zone, room_bps(room));
  }
}
