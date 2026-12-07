#include "app.hpp"

Car makeCar(int cid, const std::string &name, int grip, int power) {
  Car car;
  car.id = cid;
  car.name = name;
  car.grip = grip;
  car.power = power;
  car.score = 0;
  car.combo = 0;
  car.state = "READY";
  car.drifts = 0;
  car.spins = 0;
  return car;
}

World makeWorld() {
  World world;
  world.init = false;
  world.tick = 0;
  world.seedGrip = 50;
  world.seedPower = 50;
  return world;
}

void resetWorld(World &world, int grip, int power) {
  world.init = true;
  world.tick = 0;
  world.cars.clear();
  world.history.clear();
  world.seedGrip = grip;
  world.seedPower = power;
}

int findCar(const World &world, int cid) {
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    if (world.cars[i].id == cid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

int carCount(const World &world) {
  return static_cast<int>(world.cars.size());
}

bool isFull(const World &world) {
  return static_cast<int>(world.cars.size()) >= MAX_CARS;
}

std::vector<Car> cloneCars(const std::vector<Car> &cars) {
  std::vector<Car> out;
  for (size_t i = 0; i < cars.size(); i += 1) {
    out.push_back(cars[i]);
  }
  return out;
}
