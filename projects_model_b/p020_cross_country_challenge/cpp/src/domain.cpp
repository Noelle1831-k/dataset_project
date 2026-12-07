#include "common.hpp"

namespace engine {

namespace {

struct Terrain {
  int power_bp;
  int grip_bp;
};

const std::map<std::string, Terrain>& terrain_table() {
  static const std::map<std::string, Terrain> table = {
      {"gravel", {10000, 9000}}, {"mud", {8500, 7000}},
      {"rock", {9000, 7500}},    {"sand", {9500, 6500}},
      {"snow", {8000, 6000}},
  };
  return table;
}

struct Mods {
  int power;
  int grip;
};

const std::map<std::string, Mods>& class_table() {
  static const std::map<std::string, Mods> table = {
      {"buggy", {0, 8}}, {"truck", {6, 0}}, {"rally", {3, 3}},
  };
  return table;
}

const int kFragileLimit = 40;
const i64 kFragilePenalty = 50;

}  // namespace

bool known_class(const std::string& cls) {
  return class_table().find(cls) != class_table().end();
}

bool known_stage(const std::string& stage) {
  return terrain_table().find(stage) != terrain_table().end();
}

const std::vector<std::string>& stage_order() {
  static const std::vector<std::string> stages = {"gravel", "mud", "rock", "sand",
                                                  "snow"};
  return stages;
}

int clamp_attr(int value) {
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

bool build_vehicle(const std::string& vid, const std::string& cls, int power,
                   int grip, int durability, Vehicle& out) {
  if (!known_class(cls)) {
    return false;
  }
  if (power < 0 || power > 100 || grip < 0 || grip > 100 || durability < 0 ||
      durability > 100) {
    return false;
  }
  out.vid = vid;
  out.cls = cls;
  out.power = power;
  out.grip = grip;
  out.durability = durability;
  return true;
}

bool effective_stats(const Vehicle& vehicle, const std::string& stage, int& power,
                     int& grip) {
  auto terrain = terrain_table().find(stage);
  auto mods = class_table().find(vehicle.cls);
  if (terrain == terrain_table().end() || mods == class_table().end()) {
    return false;
  }
  int raw_power = clamp_attr(vehicle.power + mods->second.power);
  int raw_grip = clamp_attr(vehicle.grip + mods->second.grip);
  power = raw_power * terrain->second.power_bp / 10000;
  grip = raw_grip * terrain->second.grip_bp / 10000;
  return true;
}

i64 race_time(const Vehicle& vehicle, const std::string& stage) {
  int power = 0;
  int grip = 0;
  if (!effective_stats(vehicle, stage, power, grip)) {
    return -1;
  }
  i64 score = 2LL * power + grip + vehicle.durability / 5;
  i64 total = 1000000LL / (score + 100) + 100;
  if (vehicle.durability < kFragileLimit) {
    total += kFragilePenalty;
  }
  return total;
}

std::string render_vehicle(const Vehicle& vehicle) {
  std::ostringstream out;
  out << "VEHICLE vid=" << vehicle.vid << " class=" << vehicle.cls
      << " power=" << vehicle.power << " grip=" << vehicle.grip
      << " durability=" << vehicle.durability;
  return out.str();
}

}  // namespace engine
