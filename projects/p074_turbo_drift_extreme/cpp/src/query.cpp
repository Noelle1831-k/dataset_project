#include "app.hpp"

std::string formatCar(const Car &car) {
  std::string out = "CAR ";
  out += std::to_string(car.id);
  out += " " + car.name;
  out += " " + std::to_string(car.grip);
  out += " " + std::to_string(car.power);
  out += " " + std::to_string(car.score);
  out += " " + std::to_string(car.combo);
  out += " " + car.state;
  return out;
}

int findCarIndex(const World &world, int cid) {
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    if (world.cars[i].id == cid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

bool queryOne(const World &world, int cid, std::string &out) {
  int idx = findCarIndex(world, cid);
  if (idx < 0) {
    return false;
  }
  out = formatCar(world.cars[idx]);
  return true;
}

std::vector<Car> sortedById(const World &world) {
  std::vector<Car> cars = cloneCars(world.cars);
  for (size_t i = 1; i < cars.size(); i += 1) {
    Car key = cars[i];
    size_t j = i;
    while (j > 0 && cars[j - 1].id > key.id) {
      cars[j] = cars[j - 1];
      j -= 1;
    }
    cars[j] = key;
  }
  return cars;
}

std::vector<std::string> queryAll(const World &world) {
  std::vector<std::string> lines;
  std::vector<Car> cars = sortedById(world);
  for (size_t i = 0; i < cars.size(); i += 1) {
    lines.push_back(formatCar(cars[i]));
  }
  lines.push_back("END " + std::to_string(cars.size()));
  return lines;
}

std::vector<std::string> listNames(const World &world) {
  std::vector<std::string> names;
  std::vector<Car> cars = sortedById(world);
  for (size_t i = 0; i < cars.size(); i += 1) {
    names.push_back(cars[i].name);
  }
  return names;
}
