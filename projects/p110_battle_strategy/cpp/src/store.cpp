#include "app.hpp"

using namespace std;

void initWorld(World &world) {
  world.ready = false;
  world.sectors = 0;
  world.supplyTotal = 0;
  world.supplyLeft = 0;
  world.units.clear();
}

void resetWorld(World &world, int sectors, int supply) {
  world.ready = true;
  world.sectors = sectors;
  world.supplyTotal = supply;
  world.supplyLeft = supply;
  world.units.clear();
}

Unit *findUnit(World &world, int unitId) {
  for (size_t i = 0; i < world.units.size(); i += 1) {
    if (world.units[i].id == unitId) {
      return &world.units[i];
    }
  }
  return nullptr;
}

Unit *addUnit(World &world, int unitId, const string &name, int power, int sector, int cost) {
  if ((int)world.units.size() >= MAX_UNITS) {
    return nullptr;
  }
  Unit unit;
  unit.id = unitId;
  unit.name = name;
  unit.power = power;
  unit.sector = sector;
  unit.cost = cost;
  unit.status = ACTIVE;
  world.units.push_back(unit);
  world.supplyLeft -= cost;
  return &world.units.back();
}

int countStatus(const World &world, int status) {
  int total = 0;
  for (const Unit &unit : world.units) {
    if (unit.status == status) {
      total += 1;
    }
  }
  return total;
}

int distinctSectors(const World &world) {
  vector<int> seen;
  for (const Unit &unit : world.units) {
    if (find(seen.begin(), seen.end(), unit.sector) == seen.end()) {
      seen.push_back(unit.sector);
    }
  }
  return (int)seen.size();
}

const char *statusName(int status) {
  if (status == DEFEATED) {
    return "DEFEATED";
  }
  return "ACTIVE";
}
