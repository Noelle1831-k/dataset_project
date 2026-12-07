#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void reg_reset(Registry &registry) {
  registry.items.clear();
  registry.next_id = 1;
}

Alien *reg_add(Registry &registry, char sector, const string &kind, i64 power, int difficulty) {
  Alien alien = dom_build(registry.next_id, sector, kind, power, difficulty);
  registry.next_id += 1;
  registry.items.push_back(alien);
  return &registry.items.back();
}

Alien *reg_find(Registry &registry, int ident) {
  for (Alien &alien : registry.items) {
    if (alien.ident == ident) return &alien;
  }
  return nullptr;
}

vector<Alien *> reg_active(Registry &registry) {
  vector<Alien *> active;
  for (Alien &alien : registry.items) {
    if (alien.status == "active") active.push_back(&alien);
  }
  return active;
}

i64 reg_active_power(Registry &registry) {
  i64 total = 0;
  for (Alien *alien : reg_active(registry)) total += alien->power;
  return total;
}

map<char, int> reg_sector_counts(Registry &registry) {
  map<char, int> counts;
  for (Alien *alien : reg_active(registry)) counts[alien->sector] += 1;
  return counts;
}

}
