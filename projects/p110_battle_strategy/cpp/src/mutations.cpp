#include "app.hpp"

using namespace std;

string deploy(World &world, const vector<string> &tokens) {
  if (tokens.size() != 6) {
    return "ERR ARGS";
  }
  int unitId = 0;
  if (!parsePositive(tokens[1], &unitId) || unitId > 1000000) {
    return "ERR ID";
  }
  if (!validName(tokens[2])) {
    return "ERR NAME";
  }
  int power = 0;
  if (!parsePositive(tokens[3], &power) || power > 1000) {
    return "ERR POWER";
  }
  int sector = 0;
  if (!parsePositive(tokens[4], &sector) || sector > world.sectors) {
    return "ERR SECTOR";
  }
  int cost = 0;
  if (!parseNonNegative(tokens[5], &cost)) {
    return "ERR COST";
  }
  if (findUnit(world, unitId) != nullptr) {
    return "ERR DUP";
  }
  if (cost > world.supplyLeft) {
    return "ERR SUPPLY";
  }
  if ((int)world.units.size() >= MAX_UNITS) {
    return "ERR CAPACITY";
  }
  Unit *unit = addUnit(world, unitId, tokens[2], power, sector, cost);
  return "OK DEPLOY " + to_string(unit->id) + " " + unit->name;
}

string moveUnit(World &world, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return "ERR ARGS";
  }
  int unitId = 0;
  if (!parsePositive(tokens[1], &unitId)) {
    return "ERR ID";
  }
  Unit *unit = findUnit(world, unitId);
  if (unit == nullptr) {
    return "ERR ID";
  }
  if (unit->status != ACTIVE) {
    return "ERR STATUS";
  }
  int sector = 0;
  if (!parsePositive(tokens[2], &sector) || sector > world.sectors) {
    return "ERR SECTOR";
  }
  if (sector == unit->sector) {
    return "ERR SAME";
  }
  unit->sector = sector;
  return "OK MOVE " + to_string(unit->id) + " " + to_string(sector);
}

string resolveCombat(Unit &attacker, Unit &target) {
  int diff = attacker.power - target.power;
  if (diff > 2) {
    int cut = target.power / 5;
    target.status = DEFEATED;
    attacker.power = attacker.power - cut;
    if (attacker.power < 1) {
      attacker.power = 1;
    }
    return "WIN";
  } else if (diff >= -2) {
    attacker.power -= 5;
    target.power -= 5;
    if (attacker.power < 1) {
      attacker.power = 1;
    }
    if (target.power < 1) {
      target.power = 1;
    }
    return "DRAW";
  } else {
    attacker.power -= 15;
    if (attacker.power < 1) {
      attacker.power = 1;
    }
    return "LOSE";
  }
}

string act(World &world, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return "ERR ARGS";
  }
  int attackerId = 0;
  int targetId = 0;
  if (!parsePositive(tokens[1], &attackerId) || !parsePositive(tokens[2], &targetId)) {
    return "ERR ID";
  }
  Unit *attacker = findUnit(world, attackerId);
  Unit *target = findUnit(world, targetId);
  if (attacker == nullptr || target == nullptr) {
    return "ERR ID";
  }
  if (attackerId == targetId) {
    return "ERR TARGET";
  }
  if (attacker->status != ACTIVE || target->status != ACTIVE) {
    return "ERR STATUS";
  }
  if (attacker->sector != target->sector) {
    return "ERR RANGE";
  }
  string result = resolveCombat(*attacker, *target);
  return "OK ACT " + to_string(attackerId) + " " + to_string(targetId) + " " + result;
}
