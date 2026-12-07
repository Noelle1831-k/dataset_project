#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

char dom_sector(const string &raw, bool &ok) {
  ok = raw.size() == 1;
  if (!ok) return ' ';
  char ch = static_cast<char>(toupper(raw[0]));
  ok = ch >= 'A' && ch <= 'Z';
  return ok ? ch : ' ';
}

bool dom_valid_type(const string &kind) {
  return kind == "drone" || kind == "brute" || kind == "boss";
}

bool dom_valid_weapon(const string &weapon) {
  return weapon == "rifle" || weapon == "plasma" || weapon == "emp";
}

Alien dom_build(int ident, char sector, const string &kind, i64 power, int difficulty) {
  int hp_factor = 3, diff_factor = 10, score_factor = 2, bonus = 5;
  if (kind == "brute") { hp_factor = 5; diff_factor = 18; score_factor = 3; bonus = 10; }
  if (kind == "boss") { hp_factor = 8; diff_factor = 30; score_factor = 5; bonus = 20; }
  Alien alien;
  alien.ident = ident; alien.sector = sector; alien.kind = kind; alien.power = power;
  alien.max_hp = power * hp_factor + difficulty * diff_factor;
  alien.hp = alien.max_hp; alien.reward = power * score_factor + bonus;
  return alien;
}

i64 dom_damage(const string &kind, const string &weapon, int difficulty) {
  i64 base = 30, per_level = 5;
  if (weapon == "plasma") { base = 55; per_level = 8; }
  if (weapon == "emp") { base = 45; per_level = 6; }
  i64 raw = base + per_level * difficulty;
  if (kind == "boss") raw -= 15;
  return max<i64>(5, raw);
}

string dom_threat(i64 total_power) {
  if (total_power <= 500) return "LOW";
  if (total_power <= 1500) return "GUARDED";
  if (total_power <= 4000) return "ELEVATED";
  return "CRITICAL";
}

}
