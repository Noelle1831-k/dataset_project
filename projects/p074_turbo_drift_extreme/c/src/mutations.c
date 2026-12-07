#include "app.h"

int valid_tier(int tier) {
  if (tier < 1) {
    return 0;
  }
  return tier <= 4;
}

int base_gain(const Car *car, int tier, int quality) {
  int raw = tier * quality * (car->grip + car->power);
  return raw / 100;
}

int apply_drift(World *world, Car *car, int tier, int quality) {
  (void)world;
  int gain = base_gain(car, tier, quality);
  if (car->combo >= 3) {
    gain = gain * 2;
  }
  car->drifts += 1;
  if (quality < 20) {
    gain = gain / 2;
    car->combo = 0;
    car->state = STATE_SPIN;
    car->spins += 1;
  } else {
    car->combo += 1;
    car->state = STATE_DRIFT;
    if (quality >= 90) {
      gain = gain + tier * 5;
    }
  }
  car->score += gain;
  return gain;
}

int advance_tick(World *world) {
  world->tick += 1;
  for (int i = 0; i < world->count; i += 1) {
    Car *car = &world->cars[i];
    if (car->state == STATE_SPIN) {
      car->state = STATE_READY;
      continue;
    }
    if (car->combo > 0) {
      car->combo -= 1;
    }
    if (car->combo == 0 && car->state == STATE_DRIFT) {
      car->state = STATE_READY;
    }
  }
  return world->tick;
}

int step_world(World *world, int n) {
  int step = 0;
  while (step < n) {
    advance_tick(world);
    step += 1;
  }
  return world->tick;
}

const char *add_car(World *world, int cid, const char *name, int grip, int power) {
  if (find_car(world, cid) >= 0) {
    return "DUP_ID";
  }
  if (is_full(world)) {
    return "CAPACITY";
  }
  world->cars[world->count] = make_car(cid, name, grip, power);
  world->count += 1;
  return NULL;
}
