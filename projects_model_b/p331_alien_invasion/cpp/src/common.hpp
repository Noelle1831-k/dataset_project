#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Duplicate, Unknown };
struct Command { std::string name; std::unordered_map<std::string, std::string> args; };
struct ParseResult { bool ok = false; bool empty = false; std::string error; Command command; };
struct IntResult { bool ok = false; i64 value = 0; std::string error; };
struct ArgResult { bool ok = false; std::string value; std::string error; };
struct Alien {
  int ident = 0; char sector = 'A'; std::string kind; i64 power = 0, hp = 0, max_hp = 0;
  i64 reward = 0; std::string status = "active";
};
struct Registry { std::vector<Alien> items; int next_id = 1; };
struct State {
  std::string base; int difficulty = 0, revision = 0; i64 score = 0;
  bool initialized = false; Registry registry;
};
struct Journal { std::vector<State> frames; };
struct Engine { State state; Journal journal; };
struct OpsResult {
  bool ok = false; Alien *alien = nullptr; i64 damage = 0, gain = 0, total = 0;
  int revision = 0; std::string error;
};
struct RollbackResult { bool ok = false; int revision = 0, active = 0, total = 0; i64 score = 0; std::string error; };
struct FilterSpec {
  bool has_sector = false, has_type = false, has_status = false;
  char sector = 'A'; std::string type, status; int min_power = 0, max_power = 999, top = 10;
};
struct ScanResult { int matched = 0; std::vector<Alien *> chosen; };

ParseResult lex_tokenize(const std::string &line);
std::string lex_check_keys(const Command &cmd, const std::vector<std::string> &allowed);
IntResult lex_parse_int(const std::string &raw, const std::string &key, i64 low, i64 high);
ArgResult lex_require(const Command &cmd, const std::string &key);
char dom_sector(const std::string &raw, bool &ok);
bool dom_valid_type(const std::string &kind);
bool dom_valid_weapon(const std::string &weapon);
Alien dom_build(int ident, char sector, const std::string &kind, i64 power, int difficulty);
i64 dom_damage(const std::string &kind, const std::string &weapon, int difficulty);
std::string dom_threat(i64 total_power);
void reg_reset(Registry &registry);
Alien *reg_add(Registry &registry, char sector, const std::string &kind, i64 power, int difficulty);
Alien *reg_find(Registry &registry, int ident);
std::vector<Alien *> reg_active(Registry &registry);
i64 reg_active_power(Registry &registry);
std::map<char, int> reg_sector_counts(Registry &registry);
void jrn_clear(Journal &journal);
void jrn_record(Journal &journal, const State &state);
int jrn_available(const Journal &journal);
bool jrn_rollback(Journal &journal, int steps, State &restored);
void ops_initialize(Engine &engine, const std::string &base, int difficulty);
OpsResult ops_deploy(Engine &engine, char sector, const std::string &kind, i64 power);
OpsResult ops_strike(Engine &engine, int ident, const std::string &weapon);
RollbackResult ops_rollback(Engine &engine, int steps);
ScanResult srch_top(Registry &registry, const FilterSpec &spec);
std::vector<std::string> met_report(const State &state);
}
