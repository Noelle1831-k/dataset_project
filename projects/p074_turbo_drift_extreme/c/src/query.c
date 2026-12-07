#include "app.h"

void format_car(const Car *car, char *out) {
  snprintf(out, LINE_LEN, "CAR %d %s %d %d %d %d %s", car->id, car->name, car->grip,
           car->power, car->score, car->combo, state_name(car->state));
}

int query_one(const World *world, int cid, char *out) {
  int idx = find_car(world, cid);
  if (idx < 0) {
    return 0;
  }
  format_car(&world->cars[idx], out);
  return 1;
}

void sorted_by_id(const World *world, Car *out) {
  for (int i = 0; i < world->count; i += 1) {
    out[i] = world->cars[i];
  }
  for (int i = 1; i < world->count; i += 1) {
    Car key = out[i];
    int j = i;
    while (j > 0 && out[j - 1].id > key.id) {
      out[j] = out[j - 1];
      j -= 1;
    }
    out[j] = key;
  }
}

int query_all(const World *world, char lines[][LINE_LEN], int max) {
  Car tmp[MAX_CARS];
  sorted_by_id(world, tmp);
  int total = 0;
  for (int i = 0; i < world->count; i += 1) {
    if (total >= max) {
      break;
    }
    format_car(&tmp[i], lines[total]);
    total += 1;
  }
  if (total < max) {
    snprintf(lines[total], LINE_LEN, "END %d", world->count);
    total += 1;
  }
  return total;
}

int list_names(const World *world, char out[][NAME_LEN], int max) {
  Car tmp[MAX_CARS];
  sorted_by_id(world, tmp);
  int total = 0;
  for (int i = 0; i < world->count; i += 1) {
    if (total >= max) {
      break;
    }
    snprintf(out[total], NAME_LEN, "%s", tmp[i].name);
    total += 1;
  }
  return total;
}
