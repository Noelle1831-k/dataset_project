#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
CommandResult failure(Status status) {
  CommandResult result;
  result.status = status;
  return result;
}

CommandResult success(const string& line) {
  CommandResult result;
  result.status = Status::Ok;
  result.lines.push_back(line);
  return result;
}

bool readInt(const string& token, i64 low, i64 high, i64& value, Status& error) {
  if (!parseInteger(token, value)) {
    error = Status::BadArg;
    return false;
  }
  if (!inRange(value, low, high)) {
    error = Status::BadRange;
    return false;
  }
  return true;
}
}  // namespace

Operations::Operations(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

CommandResult Operations::registerWarlord(const vector<string>& args) {
  if (args.size() != 5) {
    return failure(Status::BadArg);
  }
  i64 ident = 0;
  Status error = Status::Ok;
  if (!readInt(args[0], 1, kMaxId, ident, error)) {
    return failure(error);
  }
  if (!validName(args[1])) {
    return failure(Status::BadName);
  }
  Terrain terrain;
  if (!parseTerrain(args[2], terrain)) {
    return failure(Status::BadTerrain);
  }
  i64 gold = 0;
  if (!readInt(args[3], 0, kMaxGold, gold, error)) {
    return failure(error);
  }
  i64 troops = 0;
  if (!readInt(args[4], 0, kMaxTroops, troops, error)) {
    return failure(error);
  }
  if (registry_.find(ident) != nullptr) {
    return failure(Status::Exists);
  }
  if (!registry_.hasCapacity()) {
    return failure(Status::Capacity);
  }
  journal_.recordRegister(ident);
  const Warlord entity = makeWarlord(ident, args[1], terrain, gold, troops);
  registry_.add(entity);
  ostringstream line;
  line << "OK REGISTERED id=" << ident << " name=" << args[1]
       << " terrain=" << terrainName(terrain) << " power=" << entity.power();
  return success(line.str());
}

CommandResult Operations::recruit(const vector<string>& args) {
  if (args.size() != 2) {
    return failure(Status::BadArg);
  }
  i64 ident = 0;
  Status error = Status::Ok;
  if (!readInt(args[0], 1, kMaxId, ident, error)) {
    return failure(error);
  }
  i64 units = 0;
  if (!readInt(args[1], 1, kMaxTroops, units, error)) {
    return failure(error);
  }
  Warlord* entity = registry_.find(ident);
  if (entity == nullptr) {
    return failure(Status::NotFound);
  }
  if (!entity->active) {
    return failure(Status::State);
  }
  const i64 cost = units * 5;
  if (entity->gold < cost) {
    return failure(Status::Funds);
  }
  if (entity->troops + units > capacityFor(entity->level)) {
    return failure(Status::Limit);
  }
  journal_.recordSingle(*entity);
  entity->gold -= cost;
  entity->troops += units;
  ostringstream line;
  line << "OK RECRUITED id=" << ident << " units=" << units
       << " gold=" << entity->gold << " troops=" << entity->troops
       << " power=" << entity->power();
  return success(line.str());
}

CommandResult Operations::upgrade(const vector<string>& args) {
  if (args.size() != 1) {
    return failure(Status::BadArg);
  }
  i64 ident = 0;
  Status error = Status::Ok;
  if (!readInt(args[0], 1, kMaxId, ident, error)) {
    return failure(error);
  }
  Warlord* entity = registry_.find(ident);
  if (entity == nullptr) {
    return failure(Status::NotFound);
  }
  if (!entity->active) {
    return failure(Status::State);
  }
  if (entity->level >= kMaxLevel) {
    return failure(Status::Limit);
  }
  const i64 cost = entity->level * 200;
  if (entity->gold < cost) {
    return failure(Status::Funds);
  }
  journal_.recordSingle(*entity);
  entity->gold -= cost;
  entity->level += 1;
  ostringstream line;
  line << "OK UPGRADED id=" << ident << " level=" << entity->level
       << " gold=" << entity->gold << " power=" << entity->power();
  return success(line.str());
}

CommandResult Operations::march(const vector<string>& args) {
  if (args.size() != 3) {
    return failure(Status::BadArg);
  }
  i64 attackerId = 0;
  i64 targetId = 0;
  i64 sent = 0;
  Status error = Status::Ok;
  if (!readInt(args[0], 1, kMaxId, attackerId, error)) {
    return failure(error);
  }
  if (!readInt(args[1], 1, kMaxId, targetId, error)) {
    return failure(error);
  }
  if (!readInt(args[2], 1, 9999, sent, error)) {
    return failure(error);
  }
  if (attackerId == targetId) {
    return failure(Status::BadArg);
  }
  Warlord* attacker = registry_.find(attackerId);
  Warlord* target = registry_.find(targetId);
  if (attacker == nullptr || target == nullptr) {
    return failure(Status::NotFound);
  }
  if (!attacker->active || !target->active) {
    return failure(Status::State);
  }
  if (sent > attacker->troops) {
    return failure(Status::Troops);
  }
  const i64 attack =
      sent * attacker->level * attackModifier(attacker->terrain);
  const i64 defense =
      target->troops * target->level * defenseModifier(target->terrain);
  journal_.recordPair(*attacker, *target);
  ostringstream line;
  if (attack > defense) {
    const i64 spoil = target->gold / 2;
    attacker->gold += spoil;
    attacker->troops -= sent;
    attacker->territory += target->territory;
    attacker->wins += 1;
    target->gold -= spoil;
    target->troops = 0;
    target->territory = 0;
    target->losses += 1;
    target->active = false;
    line << "OK MARCH winner=" << attackerId << " loser=" << targetId
         << " spoil=" << spoil << " attack=" << attack
         << " defense=" << defense
         << " winner_power=" << attacker->power();
  } else {
    const i64 casualties =
        min(target->troops, (sent * attacker->level) / 4);
    attacker->troops -= sent;
    attacker->losses += 1;
    target->troops -= casualties;
    target->wins += 1;
    line << "OK MARCH winner=" << targetId << " loser=" << attackerId
         << " casualties=" << casualties << " attack=" << attack
         << " defense=" << defense
         << " winner_power=" << target->power();
  }
  return success(line.str());
}

CommandResult Operations::rollback(const vector<string>& args) {
  if (args.size() != 1) {
    return failure(Status::BadArg);
  }
  i64 steps = 0;
  Status error = Status::Ok;
  if (!readInt(args[0], 1, kJournalLimit, steps, error)) {
    return failure(error);
  }
  if (steps > journal_.size()) {
    return failure(Status::Empty);
  }
  journal_.replay(registry_, static_cast<int>(steps));
  ostringstream line;
  line << "OK ROLLBACK steps=" << steps << " remaining=" << journal_.size()
       << " total=" << registry_.count();
  return success(line.str());
}
