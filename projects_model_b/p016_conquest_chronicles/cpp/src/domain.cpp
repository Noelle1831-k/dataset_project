#include "common.hpp"
using namespace std;
using namespace engine;

i64 Province::score() const {
  return garrison * 3 + resource * 2 + tech * 5;
}

Province Province::clone() const {
  Province copy;
  copy.pid = pid;
  copy.terrain = terrain;
  copy.owner = owner;
  copy.garrison = garrison;
  copy.resource = resource;
  copy.tech = tech;
  return copy;
}

string engine::decodeTerrain(const string& token) {
  string terrain = token;
  for (char& ch : terrain) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  if (terrain != "plains" && terrain != "forest" &&
      terrain != "hills" && terrain != "coast") {
    throw DomainError("ARG");
  }
  return terrain;
}

Province engine::buildProvince(i64 pid, const string& terrain, i64 garrison,
                               i64 resource, i64 tech, i64 owner) {
  if (pid < ID_MIN || pid > ID_MAX ||
      garrison < 0 || garrison > GARRISON_MAX ||
      resource < 0 || resource > RESOURCE_MAX ||
      tech < 0 || tech > TECH_MAX ||
      owner < 0 || owner > OWNER_MAX) {
    throw DomainError("RANGE");
  }
  Province province;
  province.pid = pid;
  province.terrain = decodeTerrain(terrain);
  province.owner = owner;
  province.garrison = garrison;
  province.resource = resource;
  province.tech = tech;
  return province;
}

i64 engine::terrainMultiplier(const string& terrain) {
  if (terrain == "forest") {
    return 1200;
  }
  if (terrain == "hills") {
    return 1400;
  }
  if (terrain == "coast") {
    return 1100;
  }
  return 1000;
}

void engine::ensureTroops(i64 troops) {
  if (troops < TROOP_MIN || troops > TROOP_MAX) {
    throw DomainError("RANGE");
  }
}
