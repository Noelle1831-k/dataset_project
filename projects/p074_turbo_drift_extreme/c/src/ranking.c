#include "app.h"

int car_less(const Car *a, const Car *b) {
  if (a->score != b->score) {
    return a->score > b->score;
  }
  if (a->combo != b->combo) {
    return a->combo > b->combo;
  }
  return a->id < b->id;
}

void ranked(const World *world, Car *out) {
  for (int i = 0; i < world->count; i += 1) {
    out[i] = world->cars[i];
  }
  for (int i = 1; i < world->count; i += 1) {
    Car key = out[i];
    int j = i;
    while (j > 0 && car_less(&key, &out[j - 1])) {
      out[j] = out[j - 1];
      j -= 1;
    }
    out[j] = key;
  }
}

int top_k(const World *world, int top, Car *out) {
  Car tmp[MAX_CARS];
  ranked(world, tmp);
  int total = 0;
  for (int i = 0; i < world->count; i += 1) {
    if (total >= top) {
      break;
    }
    out[total] = tmp[i];
    total += 1;
  }
  return total;
}

int rank_lines(const World *world, int top, char lines[][LINE_LEN], int max) {
  Car tmp[MAX_CARS];
  int picked = top_k(world, top, tmp);
  int total = 0;
  for (int i = 0; i < picked; i += 1) {
    if (total >= max) {
      break;
    }
    snprintf(lines[total], LINE_LEN, "RANK %d %d %s %d", i + 1, tmp[i].id, tmp[i].name, tmp[i].score);
    total += 1;
  }
  if (total < max) {
    snprintf(lines[total], LINE_LEN, "END %d", picked);
    total += 1;
  }
  return total;
}

const Car *best_car(const World *world) {
  static Car holder;
  Car tmp[MAX_CARS];
  if (world->count == 0) {
    return NULL;
  }
  ranked(world, tmp);
  holder = tmp[0];
  return &holder;
}
