#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };
constexpr i64 kMaxNinjas = 64;
constexpr i64 kJournalLimit = 100;
constexpr i64 kFatigueTick = 12;
constexpr i64 kHeavyHit = 150;
constexpr i64 kLowHpPct = 20;

struct Ninja {
  std::string id;
  i64 max_hp = 1;
  i64 hp = 1;
  i64 atk = 1;
  i64 dfn = 0;
  i64 spd = 0;
  std::string style;
  std::string status = "ready";
  i64 guard = 0;
  i64 wins = 0;
};

struct Duel {
  std::string a;
  std::string b;
  i64 tick = 0;
};

struct Registry {
  std::unordered_map<std::string, Ninja> ninjas;
  std::vector<Duel> duels;
};

struct JournalFrame {
  std::string label;
  std::vector<Ninja> ninjas;
  std::vector<Duel> duels;
};

struct Journal {
  std::deque<JournalFrame> frames;
};

struct LexError {
  std::string code;
  explicit LexError(const std::string &value) : code(value) {}
};

i64 pct_hp(const Ninja &ninja);
i64 score_of(const Ninja &ninja);
bool style_beats(const std::string &attacker, const std::string &defender);
bool valid_ninja(const Ninja &ninja);

std::vector<std::string> split_tokens(const std::string &line);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens);
void require_pairs(const std::map<std::string, std::string> &pairs,
                   const std::vector<std::string> &allowed,
                   const std::vector<std::string> &required);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_id(const std::string &text);
std::string decode_choice(const std::string &text, const std::vector<std::string> &allowed);

bool reg_add(Registry &registry, const Ninja &ninja);
Ninja *reg_get(Registry &registry, const std::string &id);
std::vector<const Ninja *> reg_all(const Registry &registry);
Duel *reg_find_duel(Registry &registry, const std::string &id);
void reg_close_duel(Registry &registry, const std::string &id);
void reg_clone(const Registry &registry, std::vector<Ninja> &ninjas, std::vector<Duel> &duels);
void reg_restore(Registry &registry, const std::vector<Ninja> &ninjas, const std::vector<Duel> &duels);

void journal_push(Journal &journal, const std::string &label, const Registry &registry);
i64 journal_rollback(Registry &registry, Journal &journal, i64 count);

i64 compute_damage(const Ninja &actor, const Ninja &target, const std::string &move, i64 tick);
class Engine {
 public:
  Registry registry;
  Journal journal;
  std::vector<std::string> register_cmd(const std::map<std::string, std::string> &pairs);
  std::vector<std::string> duel_cmd(const std::map<std::string, std::string> &pairs);
  std::vector<std::string> act_cmd(const std::map<std::string, std::string> &pairs);
  std::vector<std::string> rollback_cmd(const std::map<std::string, std::string> &pairs);
};

struct FilterSpec {
  std::string style;
  std::string status;
  bool has_style = false;
  bool has_status = false;
  i64 min_hp = 0;
  i64 max_hp = 9999;
  i64 min_atk = 0;
  std::string sort = "id";
  std::string order = "asc";
  i64 top = 0;
};

i64 metric_value(const Ninja &ninja, const std::string &metric);
FilterSpec parse_filter_spec(const std::map<std::string, std::string> &pairs);
std::vector<std::string> run_filter(const Registry &registry,
                                    const std::map<std::string, std::string> &pairs);
std::vector<std::string> run_board(const Registry &registry,
                                   const std::map<std::string, std::string> &pairs);

i64 mean_value(const std::vector<i64> &values);
i64 median_value(std::vector<i64> values);
i64 percentile90_value(std::vector<i64> values);
std::vector<std::string> run_report(const Registry &registry,
                                    const std::map<std::string, std::string> &pairs);
}  // namespace engine
