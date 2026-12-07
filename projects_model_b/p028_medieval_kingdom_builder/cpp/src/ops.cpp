#include "common.hpp"

using namespace std;

namespace engine {

Status Engine::fail(const string& code) {
  printf("ERR %s\n", code.c_str());
  return Status::BadArg;
}

bool Engine::ready() {
  if (!realm.initialized) {
    fail("NO_KINGDOM");
    return false;
  }
  return true;
}

void Engine::emit(const string& line) {
  printf("%s %s\n", line.c_str(), format_state(realm).c_str());
}

bool Engine::only_keys(const ArgMap& pairs, initializer_list<const char*> keys) {
  if (pairs.size() != keys.size()) {
    return false;
  }
  for (ArgMap::const_iterator it = pairs.begin(); it != pairs.end(); ++it) {
    bool found = false;
    for (const char* key : keys) {
      if (it->first == key) {
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return true;
}

Status Engine::init(const ArgMap& pairs) {
  const char* allowed[] = {"gold", "food", "wood", "stone", "pop", "army"};
  if (pairs.size() < 4) {
    return fail("BAD_ARG");
  }
  for (ArgMap::const_iterator it = pairs.begin(); it != pairs.end(); ++it) {
    bool known = false;
    for (const char* key : allowed) {
      if (it->first == key) {
        known = true;
        break;
      }
    }
    if (!known) {
      return fail("BAD_ARG");
    }
  }
  if (realm.initialized) {
    return fail("ALREADY_INIT");
  }
  i64 gold = 0;
  i64 food = 0;
  i64 wood = 0;
  i64 stone = 0;
  i64 pop = 10;
  i64 army = 0;
  string error;
  if (!int_arg(pairs, "gold", gold, error)) {
    return fail(error);
  }
  if (!int_arg(pairs, "food", food, error)) {
    return fail(error);
  }
  if (!int_arg(pairs, "wood", wood, error)) {
    return fail(error);
  }
  if (!int_arg(pairs, "stone", stone, error)) {
    return fail(error);
  }
  if (!opt_int_arg(pairs, "pop", pop, error)) {
    return fail(error);
  }
  if (!opt_int_arg(pairs, "army", army, error)) {
    return fail(error);
  }
  const i64 pools[4] = {gold, food, wood, stone};
  for (int index = 0; index < 4; ++index) {
    if (pools[index] < 0 || pools[index] > RESOURCE_CAP) {
      return fail("BAD_VALUE");
    }
  }
  if (pop < 1 || pop > MAX_POP || army < 0 || army > MAX_ARMY) {
    return fail("BAD_VALUE");
  }
  realm.initialized = true;
  realm.gold = gold;
  realm.food = food;
  realm.wood = wood;
  realm.stone = stone;
  realm.pop = pop;
  realm.army = army;
  realm.turn = 0;
  emit("INIT ok=1");
  return Status::Ok;
}

Status Engine::build(const ArgMap& pairs) {
  if (!only_keys(pairs, {"type"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  int kind = 0;
  if (!type_index(pairs.at("type"), kind)) {
    return fail("BAD_TYPE");
  }
  Registry repo(realm);
  if (repo.full()) {
    return fail("MAX_STRUCTURES");
  }
  Cost cost = build_cost(kind);
  if (!repo.affordable(cost)) {
    return fail("NO_RESOURCES");
  }
  journal.record(realm);
  repo.pay(cost);
  Structure* item = repo.add(kind);
  string line = "BUILD ok=1 id=" + to_string(item->sid) + " type=" + kind_name(kind) +
                " level=1 cost_gold=" + to_string(cost.gold) +
                " cost_wood=" + to_string(cost.wood) +
                " cost_stone=" + to_string(cost.stone);
  emit(line);
  return Status::Ok;
}

Status Engine::upgrade(const ArgMap& pairs) {
  if (!only_keys(pairs, {"id"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  i64 sid = 0;
  string error;
  if (!int_arg(pairs, "id", sid, error)) {
    return fail(error);
  }
  Registry repo(realm);
  Structure* item = repo.find(sid);
  if (item == nullptr) {
    return fail("NOT_FOUND");
  }
  if (item->level >= MAX_LEVEL) {
    return fail("MAX_LEVEL");
  }
  Cost cost = upgrade_cost(item->kind, item->level);
  if (!repo.affordable(cost)) {
    return fail("NO_RESOURCES");
  }
  journal.record(realm);
  repo.pay(cost);
  item->level += 1;
  string line = "UPGRADE ok=1 id=" + to_string(item->sid) + " type=" + kind_name(item->kind) +
                " level=" + to_string(item->level) +
                " cost_gold=" + to_string(cost.gold) +
                " cost_wood=" + to_string(cost.wood) +
                " cost_stone=" + to_string(cost.stone);
  emit(line);
  return Status::Ok;
}

void Engine::advance_one() {
  Registry repo(realm);
  i64 farms = repo.level_sum(1);
  i64 markets = repo.level_sum(2);
  i64 castles = repo.level_sum(0);
  i64 barracks = repo.level_sum(3);
  i64 allies = ally_count(realm.treaties);
  realm.turn += 1;
  realm.gold = clamp_i64(realm.gold + 5 + 8 * markets + 2 * allies, 0, RESOURCE_CAP);
  realm.food = clamp_i64(realm.food + 4 + 6 * farms, 0, RESOURCE_CAP);
  realm.wood = clamp_i64(realm.wood + 2 + 2 * farms, 0, RESOURCE_CAP);
  realm.stone = clamp_i64(realm.stone + 1 + castles, 0, RESOURCE_CAP);
  realm.army = clamp_i64(realm.army + 4 * barracks, 0, MAX_ARMY);
  i64 balance = realm.food - realm.pop / 3;
  if (balance < 0) {
    realm.food = 0;
    realm.pop = clamp_i64(realm.pop - 2, 1, MAX_POP);
    realm.famines += 1;
  } else {
    realm.food = clamp_i64(balance, 0, RESOURCE_CAP);
    if (balance >= 20) {
      realm.pop = clamp_i64(realm.pop + 1, 1, MAX_POP);
    }
  }
}

Status Engine::tick(const ArgMap& pairs) {
  if (!only_keys(pairs, {"turns"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  i64 turns = 0;
  string error;
  if (!int_arg(pairs, "turns", turns, error)) {
    return fail(error);
  }
  if (turns < 1 || turns > MAX_TURNS) {
    return fail("BAD_VALUE");
  }
  journal.record(realm);
  for (i64 step = 0; step < turns; ++step) {
    advance_one();
  }
  emit("TICK ok=1 turns=" + to_string(turns) + " famine_total=" + to_string(realm.famines));
  return Status::Ok;
}

Status Engine::diplomacy(const ArgMap& pairs) {
  if (!only_keys(pairs, {"faction", "stance"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  string faction;
  string error;
  if (!word_arg(pairs, "faction", faction, error)) {
    return fail(error);
  }
  int stance = 0;
  if (!stance_index(pairs.at("stance"), stance)) {
    return fail("BAD_STANCE");
  }
  StanceMap::const_iterator current = realm.treaties.find(faction);
  if (current != realm.treaties.end() && current->second == stance) {
    return fail("DUPLICATE");
  }
  if (current == realm.treaties.end() &&
      static_cast<i64>(realm.treaties.size()) >= MAX_TREATIES) {
    return fail("MAX_TREATIES");
  }
  journal.record(realm);
  realm.treaties[faction] = stance;
  string line = "DIPLOMACY ok=1 faction=" + faction + " stance=" + stance_name(stance) +
                " treaties=" + to_string(realm.treaties.size()) +
                " allies=" + to_string(ally_count(realm.treaties));
  emit(line);
  return Status::Ok;
}

Status Engine::march(const ArgMap& pairs) {
  if (!only_keys(pairs, {"faction", "troops"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  string faction;
  string error;
  if (!word_arg(pairs, "faction", faction, error)) {
    return fail(error);
  }
  i64 troops = 0;
  if (!int_arg(pairs, "troops", troops, error)) {
    return fail(error);
  }
  if (troops < 1 || troops > MAX_ARMY) {
    return fail("BAD_VALUE");
  }
  int stance = static_cast<int>(Stance::Neutral);
  StanceMap::const_iterator found = realm.treaties.find(faction);
  if (found != realm.treaties.end()) {
    stance = found->second;
  }
  if (stance == static_cast<int>(Stance::Ally)) {
    return fail("ALLIED");
  }
  if (realm.army < troops) {
    return fail("NO_ARMY");
  }
  journal.record(realm);
  i64 foe = 40 + faction_hash(faction) % 60;
  if (stance == static_cast<int>(Stance::War)) {
    foe -= 15;
  } else {
    foe += 10;
  }
  i64 power = troops * 2 + realm.defense();
  realm.army -= troops;
  string result;
  i64 loot = 0;
  if (power >= foe) {
    loot = 10 + troops / 5;
    realm.gold = clamp_i64(realm.gold + loot, 0, RESOURCE_CAP);
    realm.wins += 1;
    result = "win";
  } else {
    realm.army = clamp_i64(realm.army - troops / 2, 0, MAX_ARMY);
    realm.gold = clamp_i64(realm.gold - 25, 0, RESOURCE_CAP);
    realm.losses += 1;
    result = "loss";
  }
  string line = "MARCH ok=1 faction=" + faction + " result=" + result +
                " power=" + to_string(power) + " foe=" + to_string(foe) +
                " troops=" + to_string(troops) + " loot=" + to_string(loot) +
                " wins=" + to_string(realm.wins) + " losses=" + to_string(realm.losses);
  emit(line);
  return Status::Ok;
}

Status Engine::rollback(const ArgMap& pairs) {
  if (!only_keys(pairs, {"steps"})) {
    return fail("BAD_ARG");
  }
  if (!ready()) {
    return Status::NotFound;
  }
  i64 steps = 0;
  string error;
  if (!int_arg(pairs, "steps", steps, error)) {
    return fail(error);
  }
  if (steps < 1 || steps > JOURNAL_LIMIT) {
    return fail("BAD_VALUE");
  }
  Kingdom restored;
  if (!journal.restore(steps, restored)) {
    return fail("NO_HISTORY");
  }
  realm = restored;
  emit("ROLLBACK ok=1 steps=" + to_string(steps) + " restored=" + to_string(steps));
  return Status::Ok;
}

}  // namespace engine
