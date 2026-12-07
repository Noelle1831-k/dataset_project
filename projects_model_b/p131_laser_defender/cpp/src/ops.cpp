#include "../src/common.hpp"
using namespace std;
using namespace engine;

Result engine::spawn(State &state, const string &ident, int hp, int armor, int lane, int speed) {
 Result result;
 if (!active(state)) { result.ok = false; result.error = "ERR STATE arena unavailable"; return result; }
 Enemy enemy = make_enemy(ident, hp, armor, lane, speed); string error;
 if (Registry(state).add(enemy, error) != Status::Ok) { result.ok = false; result.error = error; return result; }
 result.lines.push_back("OK SPAWN id=" + ident + " hp=" + to_string(hp) + " armor=" + to_string(armor) +
  " lane=" + to_string(lane) + " distance=" + to_string(enemy.distance));
 return result;
}

Result engine::shield(State &state, const string &mode, int amount) {
 Result result; if (!active(state)) { result.ok = false; result.error = "ERR STATE arena unavailable"; return result; }
 if (mode == "RAISE") { state.barrier = min(100, state.barrier + amount);
  result.lines.push_back("OK SHIELD mode=RAISE barrier=" + to_string(state.barrier)); return result; }
 if (mode == "DEFLECT") { state.charges = min(5, state.charges + amount);
  result.lines.push_back("OK SHIELD mode=DEFLECT charges=" + to_string(state.charges)); return result; }
 int repaired = min(amount, min(state.barrier / 2, 100 - state.hull));
 if (repaired <= 0) { result.ok = false; result.error = "ERR RESOURCE recharge unavailable"; return result; }
 state.barrier -= repaired * 2; state.hull += repaired;
 result.lines.push_back("OK SHIELD mode=RECHARGE hull=" + to_string(state.hull) + " barrier=" +
  to_string(state.barrier) + " repaired=" + to_string(repaired)); return result;
}

Result engine::tick(State &state, int count) {
 Result result; if (!active(state)) { result.ok = false; result.error = "ERR STATE arena unavailable"; return result; }
 int processed = 0;
 while (processed < count && !state.game_over) {
  ++processed; ++state.tick; Registry registry(state); vector<Enemy *> ordered = registry.ordered();
  for (Enemy *enemy : ordered) enemy->distance = max(0, enemy->distance - enemy->speed);
  for (Enemy *enemy : ordered) {
   if (enemy->distance != 0) continue;
   Enemy hit = *enemy; Enemy removed; registry.remove(hit.ident, removed);
   if (state.charges > 0) { --state.charges; ++state.deflects;
    result.lines.push_back("EVENT DEFLECT id=" + hit.ident + " tick=" + to_string(state.tick)); continue; }
   int raw = state.difficulty + hit.armor + hit.speed, absorbed = min(state.barrier, raw);
   state.barrier -= absorbed; state.hull = max(0, state.hull - (raw - absorbed)); ++state.breaches;
   state.score = max(0, state.score - 10);
   result.lines.push_back("EVENT BREACH id=" + hit.ident + " damage=" + to_string(raw) + " absorbed=" +
    to_string(absorbed) + " hull=" + to_string(state.hull));
  }
  state.barrier = min(100, state.barrier + state.shield_level);
  if (state.hull == 0) state.game_over = true;
 }
 result.lines.push_back("OK TICK ticks=" + to_string(processed) + " tick=" + to_string(state.tick) + " hull=" +
  to_string(state.hull) + " barrier=" + to_string(state.barrier) + " enemies=" +
  to_string(state.enemies.size()) + " game=" + (state.game_over ? "DOWN" : "ACTIVE"));
 return result;
}

Result engine::fire(State &state, const string &ident, int power, bool focus) {
 Result result; if (!active(state)) { result.ok = false; result.error = "ERR STATE arena unavailable"; return result; }
 Registry registry(state); Enemy *enemy = registry.get(ident);
 if (!enemy) { result.ok = false; result.error = "ERR NOT_FOUND id=" + ident; return result; }
 ++state.shots; int damage = state.laser * 2 + power + (focus ? 4 : 0) - enemy->armor;
 if (damage <= 0) { result.lines.push_back("MISS id=" + ident + " damage=0 hp=" + to_string(enemy->hp)); return result; }
 ++state.hits; state.damage += min(damage, enemy->hp); enemy->hp -= damage;
 if (enemy->hp > 0) { result.lines.push_back("HIT id=" + ident + " damage=" + to_string(damage) + " hp=" + to_string(enemy->hp)); return result; }
 Enemy killed = *enemy; Enemy removed; registry.remove(ident, removed); ++state.kills; ++state.salvage;
 state.score += killed.max_hp + killed.armor * 2 + killed.speed * 4;
 state.laser = min(5, 1 + state.kills / 3); state.shield_level = min(3, 1 + state.kills / 5);
 result.lines.push_back("KILL id=" + ident + " damage=" + to_string(damage) + " score=" + to_string(state.score) +
  " laser=" + to_string(state.laser) + " shield=" + to_string(state.shield_level));
 return result;
}
