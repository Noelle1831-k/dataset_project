#include "app.hpp"

int totalScore(const World &world) {
  int total = 0;
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    total += world.cars[i].score;
  }
  return total;
}

int maxScore(const World &world) {
  int best = 0;
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    if (world.cars[i].score > best) {
      best = world.cars[i].score;
    }
  }
  return best;
}

int minScore(const World &world) {
  int low = 0;
  bool seen = false;
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    int value = world.cars[i].score;
    if (!seen || value < low) {
      low = value;
      seen = true;
    }
  }
  if (!seen) {
    return 0;
  }
  return low;
}

int meanScore(const World &world) {
  int count = carCount(world);
  if (count == 0) {
    return 0;
  }
  return totalScore(world) / count;
}

int sumField(const World &world, const std::string &key) {
  int total = 0;
  for (size_t i = 0; i < world.cars.size(); i += 1) {
    if (key == "drifts") {
      total += world.cars[i].drifts;
    } else if (key == "spins") {
      total += world.cars[i].spins;
    } else if (key == "combo") {
      total += world.cars[i].combo;
    } else {
      total += world.cars[i].score;
    }
  }
  return total;
}

int spreadScore(const World &world) {
  if (world.cars.empty()) {
    return 0;
  }
  return maxScore(world) - minScore(world);
}

std::vector<std::string> statsLines(const World &world) {
  std::vector<std::string> lines;
  std::string line = "STATS ";
  line += std::to_string(carCount(world));
  line += " " + std::to_string(totalScore(world));
  line += " " + std::to_string(meanScore(world));
  line += " " + std::to_string(maxScore(world));
  line += " " + std::to_string(sumField(world, "drifts"));
  line += " " + std::to_string(sumField(world, "spins"));
  lines.push_back(line);
  Car top;
  if (bestCar(world, top)) {
    std::string best = "BEST ";
    best += std::to_string(top.id);
    best += " " + top.name;
    best += " " + std::to_string(top.score);
    lines.push_back(best);
  } else {
    lines.push_back("BEST NONE");
  }
  return lines;
}
