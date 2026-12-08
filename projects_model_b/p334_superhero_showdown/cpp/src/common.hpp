#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 ID_MAX_LEN = 24;
constexpr i64 INT_DIGITS_MAX = 12;
constexpr i64 MAX_HEROES = 64;
constexpr i64 MAX_VILLAINS = 32;
constexpr i64 JOURNAL_CAP = 4096;
constexpr i64 CRIT_COMBO = 5;
constexpr i64 ARMOR_BPS_MAX = 9000;
constexpr i64 POWER_MIN = 1;
constexpr i64 POWER_MAX = 999;
constexpr i64 AGILITY_MIN = 1;
constexpr i64 AGILITY_MAX = 999;
constexpr i64 ENERGY_MIN = 0;
constexpr i64 ENERGY_MAX = 100000;
constexpr i64 COMBO_MIN = 1;
constexpr i64 COMBO_MAX = 20;
constexpr i64 HP_MIN = 1;
constexpr i64 HP_MAX = 100000;
constexpr i64 THREAT_MIN = 1;
constexpr i64 THREAT_MAX = 10;
constexpr i64 TOPK_MIN = 1;
constexpr i64 TOPK_MAX = 64;
constexpr i64 DAMAGE_MIN = 0;
constexpr i64 DAMAGE_MAX = 1000000000;

struct Hero {
  std::string hid;
  std::string name;
  i64 power = 0;
  i64 agility = 0;
  i64 energy = 0;
  i64 energyMax = 0;
  i64 strikes = 0;
  i64 totalDamage = 0;
};

struct Villain {
  std::string vid;
  i64 hp = 0;
  i64 hpMax = 0;
  i64 armor = 0;
  i64 threat = 0;
  i64 strikes = 0;
  i64 totalDamage = 0;
};

struct Registry {
  std::unordered_map<std::string, Hero> heroes;
  std::unordered_map<std::string, Villain> villains;
  std::vector<std::string> heroOrder;
  std::vector<std::string> villainOrder;
};

struct StrikeRecord {
  std::string hid;
  std::string vid;
  i64 energyBefore = 0;
  i64 hpBefore = 0;
  i64 damage = 0;
};

struct Journal {
  std::vector<StrikeRecord> records;
  std::vector<i64> damages;
  i64 capacity = JOURNAL_CAP;
};

struct TextResult {
  Status status = Status::Ok;
  std::string value;
  std::string err;
};

struct FieldResult {
  Status status = Status::Ok;
  i64 value = 0;
  std::string err;
};

struct Stats {
  i64 count = 0;
  i64 total = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 maxValue = 0;
};

struct DispatchResult {
  std::vector<std::string> lines;
  bool stop = false;
};

std::vector<std::string> lex_split(const std::string& line);
bool lex_validId(const std::string& text);
bool lex_decodeKv(const std::vector<std::string>& tokens, Fields& out, std::string& err);
TextResult lex_requireField(const Fields& fields, const std::string& key);
FieldResult lex_decodeRange(const std::string& text, i64 low, i64 high);
std::string lex_rejectUnknown(const Fields& fields, const std::vector<std::string>& allowed);

Hero dom_makeHero(const std::string& hid, const std::string& name, i64 power, i64 agility, i64 energy);
Villain dom_makeVillain(const std::string& vid, i64 hp, i64 armor, i64 threat);
bool dom_heroInvariant(const Hero& hero);
bool dom_villainInvariant(const Villain& villain);
bool dom_villainDefeated(const Villain& villain);
i64 dom_comboCost(i64 combo);
i64 dom_rawPower(i64 power, i64 agility, i64 combo);
i64 dom_armorReduce(i64 raw, i64 armor);
i64 dom_critScale(i64 effective, i64 combo);
i64 dom_strikeDamage(i64 power, i64 agility, i64 combo, i64 armor, i64 hp);

void reg_addHero(Registry& registry, const Hero& hero);
void reg_addVillain(Registry& registry, const Villain& villain);
Hero* reg_findHero(Registry& registry, const std::string& hid);
const Hero* reg_findHero(const Registry& registry, const std::string& hid);
Villain* reg_findVillain(Registry& registry, const std::string& vid);
const Villain* reg_findVillain(const Registry& registry, const std::string& vid);
i64 reg_heroCount(const Registry& registry);
i64 reg_villainCount(const Registry& registry);
std::vector<const Hero*> reg_allHeroes(const Registry& registry);
std::vector<const Villain*> reg_allVillains(const Registry& registry);
i64 reg_defeatedCount(const Registry& registry);

std::vector<std::string> ops_roster(Registry& registry, const Fields& fields);
std::vector<std::string> ops_summon(Registry& registry, const Fields& fields);
std::vector<std::string> ops_strike(Registry& registry, Journal& journal, const Fields& fields);
std::vector<std::string> ops_rollback(Registry& registry, Journal& journal, const Fields& fields);
FieldResult ops_fieldInt(const Fields& fields, const std::string& key, i64 low, i64 high);

bool jrn_full(const Journal& journal);
i64 jrn_size(const Journal& journal);
void jrn_record(Journal& journal, const std::string& hid, const std::string& vid,
                i64 energyBefore, i64 hpBefore, i64 damage);
i64 jrn_rollback(Journal& journal, Registry& registry, i64 count);

std::vector<const Hero*> srch_topHeroes(Registry& registry, i64 limit, i64 minDamage);

Stats met_summarize(const std::vector<i64>& damages);
std::string met_report(const Registry& registry, const Journal& journal);
std::string met_villain(const Villain& villain);
std::vector<std::string> met_leaderboard(const std::vector<const Hero*>& heroes);

}  // namespace engine

#endif
