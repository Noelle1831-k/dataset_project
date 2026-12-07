#include "common.hpp"
using namespace std;
using namespace engine;

i64 Warlord::power() const {
  return troops * level + gold / 2 + territory * 100;
}

bool Warlord::isActive() const {
  return active;
}

Warlord engine::makeWarlord(i64 ident, const string& name, Terrain terrain,
                            i64 gold, i64 troops) {
  Warlord entity;
  entity.ident = ident;
  entity.name = name;
  entity.terrain = terrain;
  entity.gold = gold;
  entity.troops = troops;
  return entity;
}

i64 engine::attackModifier(Terrain terrain) {
  switch (terrain) {
    case Terrain::Plains: return 120;
    case Terrain::Forest: return 90;
    case Terrain::Hills: return 100;
    case Terrain::Desert: return 80;
    case Terrain::Coast: return 95;
  }
  return 100;
}

i64 engine::defenseModifier(Terrain terrain) {
  switch (terrain) {
    case Terrain::Plains: return 100;
    case Terrain::Forest: return 140;
    case Terrain::Hills: return 130;
    case Terrain::Desert: return 90;
    case Terrain::Coast: return 110;
  }
  return 100;
}

i64 engine::capacityFor(i64 level) {
  return level * 1000;
}

Terrain engine::terrainAt(int index) {
  switch (index) {
    case 0: return Terrain::Plains;
    case 1: return Terrain::Forest;
    case 2: return Terrain::Hills;
    case 3: return Terrain::Desert;
    default: return Terrain::Coast;
  }
}

const char* engine::terrainName(Terrain terrain) {
  switch (terrain) {
    case Terrain::Plains: return "PLAINS";
    case Terrain::Forest: return "FOREST";
    case Terrain::Hills: return "HILLS";
    case Terrain::Desert: return "DESERT";
    case Terrain::Coast: return "COAST";
  }
  return "PLAINS";
}
