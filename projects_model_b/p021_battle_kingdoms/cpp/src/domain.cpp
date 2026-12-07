#include "common.hpp"

using namespace std;
using namespace engine;

i64 Kingdom::total_troops() const {
  return spear + archer + knight;
}

i64 Kingdom::power() const {
  i64 score = 10 * farms + 15 * mines + 20 * barracks + 25 * walls;
  score += 12 * spear + 18 * archer + 30 * knight;
  score += gold / 100 + wood / 100 + stone / 100;
  return score;
}

i64 Kingdom::attack_power() const {
  return 12 * spear + 18 * archer + 30 * knight + 20 * barracks;
}

i64 Kingdom::defense_power() const {
  return 10 * spear + 24 * archer + 34 * knight + 25 * walls + 15 * barracks;
}

void Kingdom::apply_losses(i64 basis_points) {
  spear -= spear * basis_points / 10000;
  archer -= archer * basis_points / 10000;
  knight -= knight * basis_points / 10000;
}

Kingdom engine::make_kingdom(const string &name, i64 gold, i64 wood, i64 stone) {
  Kingdom kingdom;
  kingdom.name = name;
  kingdom.gold = gold;
  kingdom.wood = wood;
  kingdom.stone = stone;
  return kingdom;
}

pair<i64, i64> engine::build_price(const string &kind, i64 count) {
  map<string, pair<i64, i64>> prices = {
      {"FARM", {50, 30}}, {"MINE", {80, 50}}, {"BARRACKS", {120, 80}}, {"WALL", {100, 40}}};
  pair<i64, i64> price = prices.at(kind);
  return {price.first * count, price.second * count};
}

pair<i64, i64> engine::recruit_price(const string &unit, i64 count) {
  map<string, pair<i64, i64>> prices = {
      {"SPEAR", {20, 10}}, {"ARCHER", {35, 25}}, {"KNIGHT", {60, 20}}};
  pair<i64, i64> price = prices.at(unit);
  return {price.first * count, price.second * count};
}

i64 engine::scaled_strength(i64 base, i64 basis_points) {
  return base * basis_points / 10000;
}
