#ifndef BATTLE_KINGDOMS_COMMON_HPP
#define BATTLE_KINGDOMS_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 RESOURCE_CAP = 999999;
constexpr i64 BUILD_CAP = 200;
constexpr i64 UNIT_CAP = 5000;
constexpr i64 BUILD_LIMIT = 50;
constexpr i64 RECRUIT_LIMIT = 500;
constexpr int MAX_NAME_LEN = 16;
constexpr int MAX_RANK = 50;

extern const char *const KINDS[4];
extern const char *const UNITS[3];
extern const char *const TERRAINS[4];

class ArgError : public std::runtime_error {
 public:
  explicit ArgError(const std::string &code) : std::runtime_error(code), code_(code) {}
  const std::string &code() const { return code_; }
 private:
  std::string code_;
};

bool is_letter(char ch);
bool is_digit(char ch);
bool is_name(const std::string &token);
std::vector<std::string> tokenize(const std::string &line);
void require_args(const std::vector<std::string> &tokens, std::size_t expected);
std::string parse_name(const std::string &token);
i64 parse_int(const std::string &token, i64 low, i64 high);
std::string parse_choice(const std::string &token, const char *const *allowed, int count,
                         const std::string &code);

struct Kingdom {
  std::string name;
  i64 gold = 0;
  i64 wood = 0;
  i64 stone = 0;
  i64 farms = 0;
  i64 mines = 0;
  i64 barracks = 0;
  i64 walls = 0;
  i64 spear = 0;
  i64 archer = 0;
  i64 knight = 0;
  i64 raids_won = 0;
  i64 raids_lost = 0;
  std::string status = "ACTIVE";
  i64 total_troops() const;
  i64 power() const;
  i64 attack_power() const;
  i64 defense_power() const;
  void apply_losses(i64 basis_points);
};

Kingdom make_kingdom(const std::string &name, i64 gold, i64 wood, i64 stone);
std::pair<i64, i64> build_price(const std::string &kind, i64 count);
std::pair<i64, i64> recruit_price(const std::string &unit, i64 count);
i64 scaled_strength(i64 base, i64 basis_points);

struct Snapshot {
  i64 tick = 0;
  std::unordered_map<std::string, Kingdom> kingdoms;
};

struct Totals {
  i64 kingdoms = 0, active = 0, fallen = 0, gold = 0, wood = 0, stone = 0;
  i64 troops = 0, power = 0, raids_won = 0, raids_lost = 0;
};

class Registry {
 public:
  i64 tick = 0;
  std::size_t size() const;
  Kingdom *lookup(const std::string &name);
  const Kingdom *lookup(const std::string &name) const;
  bool insert(const Kingdom &kingdom);
  std::vector<std::string> names() const;
  std::vector<Kingdom> all() const;
  Totals tally() const;
  Snapshot snapshot() const;
  void restore(const Snapshot &snapshot);
 private:
  std::unordered_map<std::string, Kingdom> kingdoms_;
};

class JournalLog {
 public:
  std::size_t depth() const;
  bool empty() const;
  void capture(const std::string &label, const Registry &registry);
  std::size_t rollback(i64 steps, Registry &registry);
 private:
  struct Entry { std::string label; Snapshot state; };
  std::vector<Entry> entries_;
};

std::vector<std::string> op_init(Registry &registry, JournalLog &journal,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> op_build(Registry &registry, JournalLog &journal,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> op_recruit(Registry &registry, JournalLog &journal,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> op_raid(Registry &registry, JournalLog &journal,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> op_rollback(Registry &registry, JournalLog &journal,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> op_inspect(Registry &registry, const std::vector<std::string> &tokens);
std::vector<std::string> op_report(Registry &registry, JournalLog &journal,
                                   const std::vector<std::string> &tokens);

i64 metric_value(const Kingdom &kingdom, const std::string &key);
bool matches(i64 value, const std::string &op, i64 target);
std::vector<std::string> filter_lines(const std::vector<Kingdom> &kingdoms,
                                      const std::vector<std::string> &tokens);
std::vector<std::string> leaderboard_lines(const std::vector<Kingdom> &kingdoms, i64 limit);

i64 median_of(std::vector<i64> values);
i64 percentile_of(std::vector<i64> values, int percent);
std::pair<i64, i64> spread_of(std::vector<i64> values);
std::string format_state(const Kingdom &kingdom);
std::string format_summary(const Registry &registry, const JournalLog &journal);

int run_cli(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
