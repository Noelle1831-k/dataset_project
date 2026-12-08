#include "common.hpp"

using namespace std;

namespace engine {

const set<string> kSpecies = {"owl", "fox", "otter", "turtle", "bear"};
const set<string> kHabitats = {"aviary", "wetland", "forest", "burrow"};
const set<string> kCareKinds = {"feed", "heal", "enrich"};
const set<string> kStatuses = {"active", "released"};

const map<string, i64> kCapacity = {
    {"aviary", 4}, {"wetland", 6}, {"forest", 5}, {"burrow", 3}};

const map<string, pair<i64, i64>> kCaring = {
    {"feed", {4, 1}}, {"heal", {2, 6}}, {"enrich", {7, 0}}};

i64 score_of(const Animal& animal) {
  return animal.wellness * 10 + animal.health;
}

void apply_care(Animal& animal, const string& kind, i64 units) {
  const pair<i64, i64>& gains = kCaring.at(kind);
  animal.wellness = min(kWellbeingCap, animal.wellness + gains.first * units);
  animal.health = min(kWellbeingCap, animal.health + gains.second * units);
  animal.care_units += units;
}

Animal build_animal(const string& ident, const string& species,
                    const string& habitat, i64 health) {
  Animal animal;
  animal.ident = ident;
  animal.species = species;
  animal.habitat = habitat;
  animal.health = health;
  animal.wellness = (health * 3) / 5;
  animal.status = "active";
  animal.care_units = 0;
  return animal;
}

bool can_release(const Animal& animal) {
  return animal.status == "active" && animal.wellness >= kReleaseFloor;
}

bool is_outlier(i64 wellness, i64 mean) {
  const i64 delta = wellness >= mean ? wellness - mean : mean - wellness;
  return delta >= kOutlierBand;
}

}  // namespace engine
