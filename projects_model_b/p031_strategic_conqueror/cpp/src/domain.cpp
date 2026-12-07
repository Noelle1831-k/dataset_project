#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> TERRAINS = {"plain", "forest", "hill", "mountain"};
const vector<string> OWNERS = {"neutral", "empire", "enemy"};
}  // namespace

i64 engine::terrain_bp(const string &terrain) {
  if (terrain == "forest") return 150;
  if (terrain == "hill") return 200;
  if (terrain == "mountain") return 300;
  return 100;
}

i64 engine::territory_power(const Territory &territory) {
  i64 base = territory.defense * terrain_bp(territory.terrain) / 100;
  return territory.owner == 2 ? base + 50 : base;
}

string engine::owner_name(int owner) {
  if (owner >= 0 && owner < static_cast<int>(OWNERS.size())) return OWNERS[owner];
  return "neutral";
}

vector<Territory> engine::make_world(int regions) {
  vector<Territory> world;
  for (int tid = 1; tid <= regions; ++tid) {
    Territory territory;
    territory.tid = tid;
    territory.terrain = TERRAINS[static_cast<size_t>((tid - 1) % 4)];
    territory.value = 40 + ((tid * 37) % 160);
    territory.defense = 20 + ((tid * 53) % 130);
    territory.owner = tid == 1 ? 1 : (tid % 11 == 0 ? 2 : 0);
    world.push_back(territory);
  }
  return world;
}

Territory engine::clone_territory(const Territory &territory) {
  return territory;
}

string engine::territory_token(const Territory &territory) {
  ostringstream out;
  out << "REGION id=" << territory.tid << " terrain=" << territory.terrain
      << " value=" << territory.value << " defense=" << territory.defense
      << " owner=" << owner_name(territory.owner)
      << " power=" << territory_power(territory);
  return out.str();
}
