#include "app.h"

Car make_car(int cid, const char *name, int grip, int power) {
  Car car;
  car.id = cid;
  snprintf(car.name, NAME_LEN, "%s", name);
  car.grip = grip;
  car.power = power;
  car.score = 0;
  car.combo = 0;
  car.drifts = 0;
  car.spins = 0;
  car.state = STATE_READY;
  return car;
}

void make_world(World *world) {
  memset(world, 0, sizeof(World));
  world->init = 0;
  world->tick = 0;
  world->count = 0;
  world->hist_len = 0;
  world->seed_grip = 50;
  world->seed_power = 50;
}

void reset_world(World *world, int grip, int power) {
  world->init = 1;
  world->tick = 0;
  world->count = 0;
  world->hist_len = 0;
  world->seed_grip = grip;
  world->seed_power = power;
}

int find_car(const World *world, int cid) {
  for (int i = 0; i < world->count; i += 1) {
    if (world->cars[i].id == cid) {
      return i;
    }
  }
  return -1;
}

int car_count(const World *world) {
  return world->count;
}

int is_full(const World *world) {
  return world->count >= MAX_CARS;
}

void clone_cars(const Car *src, int n, Car *dst) {
  for (int i = 0; i < n; i += 1) {
    dst[i] = src[i];
  }
}
