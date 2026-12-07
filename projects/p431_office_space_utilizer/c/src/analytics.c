#include "app.h"

static int compare_int(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

int stats_median(const Room *rooms, int count) {
  if (count <= 0) {
    return 0;
  }
  int values[MAX_ROOMS];
  for (int i = 0; i < count; i += 1) {
    values[i] = rooms[i].occupancy;
  }
  qsort(values, (size_t)count, sizeof(int), compare_int);
  int slot = (count - 1) / 2;
  return values[slot];
}

int stats_hot(const Room *rooms, int count) {
  int hot = 0;
  for (int i = 0; i < count; i += 1) {
    if (room_bps(&rooms[i]) >= HOT_BPS) {
      hot += 1;
    }
  }
  return hot;
}

int stats_area(const Room *rooms, int count) {
  int area = 0;
  for (int i = 0; i < count; i += 1) {
    area += rooms[i].area;
  }
  return area;
}

void stats_command(const Store *store) {
  Room pool[MAX_ROOMS];
  int count = store_copy_rooms(store, pool, MAX_ROOMS);
  int occ = 0;
  int cap = 0;
  int bps = 0;
  query_aggregate(pool, count, &occ, &cap, &bps);
  int area = stats_area(pool, count);
  int median = stats_median(pool, count);
  int hot = stats_hot(pool, count);
  int mean = count > 0 ? (occ * 10000) / count : 0;
  int idle = cap - occ;
  printf("STATS rooms=%d cap=%d occ=%d area=%d util=%d mean_occ=%d median_occ=%d hot=%d idle=%d\n",
         count, cap, occ, area, bps, mean, median, hot, idle);
}
