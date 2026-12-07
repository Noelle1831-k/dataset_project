#include "app.hpp"

bool validTier(int tier) {
  if (tier < 1) {
    return false;
  }
  return tier <= 4;
}

int baseGain(const Car &car, int tier, int quality) {
  int raw = tier * quality * (car.grip + car.power);
  return raw / 100;
}

int applyDrift(World &world, Car &car, int tier, int quality) {
  (void)world;
  int gain = baseGain(car, tier, quality);
  if (car.combo >= 3) {
    gain = gain * 2;
  }
  car.drifts += 1;
  if (quality < 20) {
    gain = gain / 2;
    car.combo = 0;
    car.state = "SPIN";
    car.spins += 1;
  } else {
    car.combo += 1;
    car.state = "DRIFT";
    if (quality >= 90) {
      gain = gain + tier * 5;
    }
  }
  car.score += gain;
  return gain;
}

int advanceTick(World &world) {
  world.tick += 1;
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    Car &car = world.cars[i];
    if (car.state == "SPIN") {
      car.state = "READY";
      continue;
    }
    if (car.combo > 0) {
      car.combo -= 1;
    }
    if (car.combo == 0 && car.state == "DRIFT") {
      car.state = "READY";
    }
  }
  return world.tick;
}

int stepWorld(World &world, int n) {
  int step = 0;
  while (step < n) {
    advanceTick(world);
    step += 1;
  }
  return world.tick;
}

std::string addCar(World &world, int cid, const std::string &name, int grip, int power) {
  if (findCar(world, cid) >= 0) {
    return "DUP_ID";
  }
  if (isFull(world)) {
    return "CAPACITY";
  }
  world.cars.push_back(makeCar(cid, name, grip, power));
  return "";
}
