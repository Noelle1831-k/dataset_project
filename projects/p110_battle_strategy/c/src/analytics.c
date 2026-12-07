#include "app.h"

static void insertion_sort(int *data, int n) {
  int i = 1;
  while (i < n) {
    int key = data[i];
    int j = i - 1;
    while (j >= 0 && data[j] > key) {
      data[j + 1] = data[j];
      j -= 1;
    }
    data[j + 1] = key;
    i += 1;
  }
}

static int median_power(const World *world) {
  int total = world->unit_count;
  if (total == 0) {
    return 0;
  }
  int powers[MAX_UNITS];
  int i = 0;
  while (i < total) {
    powers[i] = world->units[i].power;
    i += 1;
  }
  insertion_sort(powers, total);
  int mid = total / 2;
  if (total % 2 == 1) {
    return powers[mid];
  }
  return (powers[mid - 1] + powers[mid]) / 2;
}

static int top_sector(const World *world) {
  int best = 0;
  int best_count = 0;
  int sector = 1;
  while (sector <= world->sectors) {
    int count = 0;
    int i = 0;
    while (i < world->unit_count) {
      if (world->units[i].sector == sector) {
        count += 1;
      }
      i += 1;
    }
    if (count > best_count) {
      best_count = count;
      best = sector;
    }
    sector += 1;
  }
  return best;
}

void cmd_stats(const World *world, char *tokens[], int count) {
  (void)tokens;
  if (count != 1) {
    printf("ERR ARGS\n");
    return;
  }
  int total = world->unit_count;
  int active = count_status(world, ACTIVE);
  int defeated = count_status(world, DEFEATED);
  int power_total = 0;
  int i = 0;
  while (i < total) {
    power_total += world->units[i].power;
    i += 1;
  }
  int mean = 0;
  if (total > 0) {
    mean = power_total / total;
  }
  int median = median_power(world);
  int used = distinct_sectors(world);
  printf("STATS units=%d active=%d defeated=%d power_total=%d power_mean=%d power_median=%d supply_used=%d supply_left=%d sectors_used=%d top_sector=%d\n",
         total, active, defeated, power_total, mean, median,
         world->supply_total - world->supply_left, world->supply_left,
         used, top_sector(world));
}
