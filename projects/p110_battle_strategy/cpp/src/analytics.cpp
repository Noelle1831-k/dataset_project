#include "app.hpp"

using namespace std;

static vector<int> insertionSorted(const vector<int> &values) {
  vector<int> data = values;
  size_t i = 1;
  while (i < data.size()) {
    int key = data[i];
    int j = (int)i - 1;
    while (j >= 0 && data[j] > key) {
      data[j + 1] = data[j];
      j -= 1;
    }
    data[j + 1] = key;
    i += 1;
  }
  return data;
}

static int medianPower(const vector<Unit> &units) {
  int total = (int)units.size();
  if (total == 0) {
    return 0;
  }
  vector<int> powers;
  for (const Unit &unit : units) {
    powers.push_back(unit.power);
  }
  powers = insertionSorted(powers);
  int mid = total / 2;
  if (total % 2 == 1) {
    return powers[mid];
  }
  return (powers[mid - 1] + powers[mid]) / 2;
}

static int topSector(const World &world) {
  int best = 0;
  int bestCount = 0;
  int sector = 1;
  while (sector <= world.sectors) {
    int count = 0;
    for (const Unit &unit : world.units) {
      if (unit.sector == sector) {
        count += 1;
      }
    }
    if (count > bestCount) {
      bestCount = count;
      best = sector;
    }
    sector += 1;
  }
  return best;
}

vector<string> statsCommand(const World &world, const vector<string> &tokens) {
  if (tokens.size() != 1) {
    return {"ERR ARGS"};
  }
  int total = (int)world.units.size();
  int active = countStatus(world, ACTIVE);
  int defeated = countStatus(world, DEFEATED);
  int powerTotal = 0;
  for (const Unit &unit : world.units) {
    powerTotal += unit.power;
  }
  int mean = 0;
  if (total > 0) {
    mean = powerTotal / total;
  }
  int median = medianPower(world.units);
  int used = distinctSectors(world);
  string line = "STATS units=" + to_string(total);
  line += " active=" + to_string(active);
  line += " defeated=" + to_string(defeated);
  line += " power_total=" + to_string(powerTotal);
  line += " power_mean=" + to_string(mean);
  line += " power_median=" + to_string(median);
  line += " supply_used=" + to_string(world.supplyTotal - world.supplyLeft);
  line += " supply_left=" + to_string(world.supplyLeft);
  line += " sectors_used=" + to_string(used);
  line += " top_sector=" + to_string(topSector(world));
  return {line};
}
