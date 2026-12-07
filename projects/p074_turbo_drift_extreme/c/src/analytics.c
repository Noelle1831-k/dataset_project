#include "app.h"

int total_score(const World *world) {
  int total = 0;
  for (int i = 0; i < world->count; i += 1) {
    total += world->cars[i].score;
  }
  return total;
}

int max_score(const World *world) {
  int best = 0;
  for (int i = 0; i < world->count; i += 1) {
    if (world->cars[i].score > best) {
      best = world->cars[i].score;
    }
  }
  return best;
}

int min_score(const World *world) {
  int low = 0;
  int seen = 0;
  for (int i = 0; i < world->count; i += 1) {
    int value = world->cars[i].score;
    if (!seen || value < low) {
      low = value;
      seen = 1;
    }
  }
  if (!seen) {
    return 0;
  }
  return low;
}

int mean_score(const World *world) {
  int count = car_count(world);
  if (count == 0) {
    return 0;
  }
  return total_score(world) / count;
}

int sum_field(const World *world, int field) {
  int total = 0;
  for (int i = 0; i < world->count; i += 1) {
    if (field == FIELD_DRIFTS) {
      total += world->cars[i].drifts;
    } else if (field == FIELD_SPINS) {
      total += world->cars[i].spins;
    } else {
      total += world->cars[i].combo;
    }
  }
  return total;
}

int spread_score(const World *world) {
  if (world->count == 0) {
    return 0;
  }
  return max_score(world) - min_score(world);
}

int stats_lines(const World *world, char lines[][LINE_LEN], int max) {
  int total = 0;
  if (total < max) {
    snprintf(lines[total], LINE_LEN, "STATS %d %d %d %d %d %d", car_count(world),
             total_score(world), mean_score(world), max_score(world),
             sum_field(world, FIELD_DRIFTS), sum_field(world, FIELD_SPINS));
    total += 1;
  }
  const Car *top = best_car(world);
  if (total < max) {
    if (top == NULL) {
      snprintf(lines[total], LINE_LEN, "BEST NONE");
    } else {
      snprintf(lines[total], LINE_LEN, "BEST %d %s %d", top->id, top->name, top->score);
    }
    total += 1;
  }
  return total;
}
