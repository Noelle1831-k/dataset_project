#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& target, Journal& history)
    : registry(target), journal(history) {}

string OperationEngine::addProvince(const vector<string>& args) {
  i64 pid = boundedInt(args[0], ID_MIN, ID_MAX);
  i64 garrison = boundedInt(args[2], 0, GARRISON_MAX);
  i64 resource = boundedInt(args[3], 0, RESOURCE_MAX);
  i64 tech = boundedInt(args[4], 0, TECH_MAX);
  i64 owner = boundedInt(args[5], 0, OWNER_MAX);
  Province province = buildProvince(pid, args[1], garrison,
                                    resource, tech, owner);
  if (registry.has(pid)) {
    throw DomainError("EXISTS");
  }
  journal.record(registry);
  registry.add(province);
  return "OK REGISTER " + to_string(pid);
}

string OperationEngine::muster(const vector<string>& args) {
  i64 pid = boundedInt(args[0], ID_MIN, ID_MAX);
  i64 troops = boundedInt(args[1], TROOP_MIN, TROOP_MAX);
  Province& province = registry.require(pid);
  if (province.owner != 1) {
    throw DomainError("STATE");
  }
  ensureTroops(troops);
  i64 cost = troops * 3;
  if (province.resource < cost) {
    throw DomainError("RESOURCE");
  }
  if (province.garrison + troops > GARRISON_MAX) {
    throw DomainError("RANGE");
  }
  journal.record(registry);
  province.resource -= cost;
  province.garrison += troops;
  return "OK MUSTER " + to_string(pid) + " " + to_string(province.garrison);
}

string OperationEngine::march(const vector<string>& args) {
  i64 source_id = boundedInt(args[0], ID_MIN, ID_MAX);
  i64 target_id = boundedInt(args[1], ID_MIN, ID_MAX);
  i64 troops = boundedInt(args[2], TROOP_MIN, TROOP_MAX);
  if (source_id == target_id) {
    throw DomainError("STATE");
  }
  Province& source = registry.require(source_id);
  Province& target = registry.require(target_id);
  if (source.owner != 1 || target.owner == 1) {
    throw DomainError("STATE");
  }
  ensureTroops(troops);
  if (source.garrison < troops) {
    throw DomainError("FORCE");
  }
  i64 attack = troops * (10000 + source.tech) / 10000;
  i64 multiplier = terrainMultiplier(target.terrain);
  i64 defence = target.garrison * multiplier / 1000;
  journal.record(registry);
  source.garrison -= troops;
  if (attack > defence) {
    target.owner = 1;
    target.garrison = max<i64>(1, (attack - defence) / 2);
    target.tech = max<i64>(target.tech, source.tech / 2);
    return "OK CONQUER " + to_string(target_id) + " " +
           to_string(target.garrison);
  }
  i64 removed = attack * 1000 / multiplier / 2;
  target.garrison = max<i64>(0, target.garrison - removed);
  return "OK REPEL " + to_string(target_id) + " " +
         to_string(target.garrison);
}
