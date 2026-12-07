#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

static Kingdom *require_active(Registry &registry, const string &name) {
  Kingdom *kingdom = registry.lookup(name);
  if (kingdom == nullptr) throw ArgError("NOT_FOUND");
  if (kingdom->status == "FALLEN") throw ArgError("FALLEN");
  return kingdom;
}

static void charge_full(const Kingdom &kingdom, i64 gold, i64 wood, i64 stone) {
  if (kingdom.gold < gold) throw ArgError("GOLD");
  if (kingdom.wood < wood) throw ArgError("WOOD");
  if (kingdom.stone < stone) throw ArgError("STONE");
}

static void settle_status(Kingdom &kingdom) {
  if (kingdom.total_troops() == 0 && kingdom.walls == 0) {
    kingdom.status = "FALLEN";
  }
}

static vector<i64> loot(Kingdom &winner, Kingdom &loser) {
  vector<i64> shares;
  const char *fields[3] = {"gold", "wood", "stone"};
  for (int index = 0; index < 3; ++index) {
    i64 *source = nullptr;
    i64 *target = nullptr;
    if (index == 0) { source = &loser.gold; target = &winner.gold; }
    if (index == 1) { source = &loser.wood; target = &winner.wood; }
    if (index == 2) { source = &loser.stone; target = &winner.stone; }
    i64 raw = *source * 3000 / 10000;
    i64 room = RESOURCE_CAP - *target;
    i64 gain = raw < room ? raw : room;
    if (gain < 0) gain = 0;
    *source -= gain;
    *target += gain;
    shares.push_back(gain);
  }
  (void)fields;
  return shares;
}

vector<string> engine::op_init(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  require_args(tokens, 4);
  string name = parse_name(tokens[0]);
  i64 gold = parse_int(tokens[1], 0, RESOURCE_CAP);
  i64 wood = parse_int(tokens[2], 0, RESOURCE_CAP);
  i64 stone = parse_int(tokens[3], 0, RESOURCE_CAP);
  if (registry.lookup(name) != nullptr) throw ArgError("EXISTS");
  journal.capture("INIT:" + name, registry);
  registry.insert(make_kingdom(name, gold, wood, stone));
  registry.tick += 1;
  return {"OK INIT " + name + " tick=" + to_string(registry.tick)};
}

vector<string> engine::op_build(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  require_args(tokens, 3);
  string name = parse_name(tokens[0]);
  string kind = parse_choice(tokens[1], KINDS, 4, "KIND");
  i64 count = parse_int(tokens[2], 1, BUILD_LIMIT);
  Kingdom *kingdom = require_active(registry, name);
  i64 *field = nullptr;
  if (kind == "FARM") field = &kingdom->farms;
  if (kind == "MINE") field = &kingdom->mines;
  if (kind == "BARRACKS") field = &kingdom->barracks;
  if (kind == "WALL") field = &kingdom->walls;
  if (*field + count > BUILD_CAP) throw ArgError("LIMIT");
  pair<i64, i64> compact = build_price(kind, count);
  i64 gold = compact.first, wood = compact.second;
  i64 stone = kind == "FARM" ? 0 : (kind == "MINE" ? 20 * count : (kind == "BARRACKS" ? 40 * count : 90 * count));
  charge_full(*kingdom, gold, wood, stone);
  journal.capture("BUILD:" + name, registry);
  *field += count;
  kingdom->gold -= gold;
  kingdom->wood -= wood;
  kingdom->stone -= stone;
  registry.tick += 1;
  return {"OK BUILD " + name + " " + kind + " " + to_string(count) + " tick=" + to_string(registry.tick)};
}

vector<string> engine::op_recruit(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  require_args(tokens, 3);
  string name = parse_name(tokens[0]);
  string unit = parse_choice(tokens[1], UNITS, 3, "UNIT");
  i64 count = parse_int(tokens[2], 1, RECRUIT_LIMIT);
  Kingdom *kingdom = require_active(registry, name);
  i64 *field = nullptr;
  if (unit == "SPEAR") field = &kingdom->spear;
  if (unit == "ARCHER") field = &kingdom->archer;
  if (unit == "KNIGHT") field = &kingdom->knight;
  if (*field + count > UNIT_CAP) throw ArgError("LIMIT");
  pair<i64, i64> compact = recruit_price(unit, count);
  i64 gold = compact.first, wood = compact.second;
  i64 stone = unit == "KNIGHT" ? 15 * count : 0;
  charge_full(*kingdom, gold, wood, stone);
  journal.capture("RECRUIT:" + name, registry);
  *field += count;
  kingdom->gold -= gold;
  kingdom->wood -= wood;
  kingdom->stone -= stone;
  registry.tick += 1;
  return {"OK RECRUIT " + name + " " + unit + " " + to_string(count) + " tick=" + to_string(registry.tick)};
}

vector<string> engine::op_raid(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  require_args(tokens, 3);
  string atk_name = parse_name(tokens[0]);
  string def_name = parse_name(tokens[1]);
  string terrain = parse_choice(tokens[2], TERRAINS, 4, "TERRAIN");
  Kingdom *attacker = require_active(registry, atk_name);
  Kingdom *defender = registry.lookup(def_name);
  if (defender == nullptr) throw ArgError("NOT_FOUND");
  if (defender->status == "FALLEN") throw ArgError("FALLEN");
  if (atk_name == def_name) throw ArgError("SELF_RAID");
  if (attacker->attack_power() == 0) throw ArgError("NO_TROOPS");
  i64 atk_bp = terrain == "PLAIN" ? 11000 : (terrain == "FOREST" ? 9000 : (terrain == "HILL" ? 8500 : 7500));
  i64 def_bp = terrain == "PLAIN" ? 9000 : (terrain == "FOREST" ? 11000 : (terrain == "HILL" ? 12000 : 13000));
  i64 atk_str = scaled_strength(attacker->attack_power(), atk_bp);
  i64 def_str = scaled_strength(defender->defense_power(), def_bp);
  i64 high = max(atk_str, def_str), low = min(atk_str, def_str);
  i64 closeness = high == 0 ? 0 : low * 10000 / high;
  bool win = atk_str > def_str;
  i64 winner_loss = 1000 + closeness * 2000 / 10000;
  i64 loser_loss = 2500 + closeness * 3000 / 10000;
  i64 atk_before = attacker->total_troops(), def_before = defender->total_troops();
  journal.capture("RAID:" + atk_name + ">" + def_name, registry);
  vector<i64> shares = {0, 0, 0};
  if (win) {
    attacker->apply_losses(winner_loss);
    defender->apply_losses(loser_loss);
    attacker->raids_won += 1;
    defender->raids_lost += 1;
    shares = loot(*attacker, *defender);
  } else {
    attacker->apply_losses(loser_loss);
    defender->apply_losses(winner_loss);
    defender->raids_won += 1;
    attacker->raids_lost += 1;
  }
  settle_status(*attacker);
  settle_status(*defender);
  registry.tick += 1;
  i64 atk_loss = atk_before - attacker->total_troops();
  i64 def_loss = def_before - defender->total_troops();
  ostringstream out;
  out << "OK RAID " << atk_name << " " << def_name << " outcome=" << (win ? "WIN" : "LOSS")
      << " terrain=" << terrain << " atk_str=" << atk_str << " def_str=" << def_str
      << " loot=" << shares[0] << "/" << shares[1] << "/" << shares[2]
      << " atk_loss=" << atk_loss << " def_loss=" << def_loss << " tick=" << registry.tick;
  return {out.str()};
}

vector<string> engine::op_rollback(Registry &registry, JournalLog &journal, const vector<string> &tokens) {
  require_args(tokens, 1);
  i64 steps = parse_int(tokens[0], 1, 9999);
  size_t reverted = journal.rollback(steps, registry);
  return {"OK ROLLBACK reverted=" + to_string(reverted) + " tick=" + to_string(registry.tick)};
}
