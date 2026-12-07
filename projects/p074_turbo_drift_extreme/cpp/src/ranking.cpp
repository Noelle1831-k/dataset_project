#include "app.hpp"

bool carLess(const Car &a, const Car &b) {
  if (a.score != b.score) {
    return a.score > b.score;
  }
  if (a.combo != b.combo) {
    return a.combo > b.combo;
  }
  return a.id < b.id;
}

std::vector<Car> ranked(const World &world) {
  std::vector<Car> cars = cloneCars(world.cars);
  for (size_t i = 1; i < cars.size(); i += 1) {
    Car key = cars[i];
    size_t j = i;
    while (j > 0 && carLess(key, cars[j - 1])) {
      cars[j] = cars[j - 1];
      j -= 1;
    }
    cars[j] = key;
  }
  return cars;
}

std::vector<Car> topK(const World &world, int top) {
  std::vector<Car> out;
  std::vector<Car> cars = ranked(world);
  for (size_t i = 0; i < cars.size(); i += 1) {
    if (static_cast<int>(out.size()) >= top) {
      break;
    }
    out.push_back(cars[i]);
  }
  return out;
}

std::vector<std::string> rankLines(const World &world, int top) {
  std::vector<std::string> lines;
  std::vector<Car> cars = topK(world, top);
  for (size_t i = 0; i < cars.size(); i += 1) {
    std::string line = "RANK ";
    line += std::to_string(i + 1);
    line += " " + std::to_string(cars[i].id);
    line += " " + cars[i].name;
    line += " " + std::to_string(cars[i].score);
    lines.push_back(line);
  }
  lines.push_back("END " + std::to_string(cars.size()));
  return lines;
}

bool bestCar(const World &world, Car &out) {
  std::vector<Car> cars = ranked(world);
  if (cars.empty()) {
    return false;
  }
  out = cars[0];
  return true;
}
