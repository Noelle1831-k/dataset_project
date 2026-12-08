#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
  Ok = 0,
  BadArg,
  NotFound,
  Empty,
  NotInit,
  AlreadyInit,
  Bankrupt,
  UnknownKind,
};

enum class ActionKind { Invest = 0, Price, Hire, Cut, Market };
constexpr int kKindCount = 5;
constexpr i64 kPriceMin = 5000;
constexpr i64 kPriceMax = 15000;
constexpr i64 kMarketMin = 0;
constexpr i64 kMarketMax = 20000;
constexpr i64 kHireMax = 50;
constexpr i64 kStepMax = 50;
constexpr i64 kMoneyMax = 1000000000000LL;
constexpr i64 kRevMax = 10000000LL;
constexpr i64 kAmountMax = 1000000000LL;
constexpr i64 kTurnStart = 1;
constexpr i64 kUndoMax = 1024;
constexpr i64 kI64Max = 9223372036854775807LL;

struct Action {
  i64 id = 0;
  ActionKind kind = ActionKind::Invest;
  i64 amount = 0;
  i64 turn = 0;
  bool voided = false;
};

struct Company {
  i64 cash = 0;
  i64 revenue = 0;
  i64 opex = 0;
  i64 price_bp = 10000;
  i64 staff = 0;
  i64 market_bp = 10000;
  i64 turn = kTurnStart;
  bool bankrupt = false;
};

struct Token {
  std::string raw;
  std::string key;
  std::string value;
  bool has_value = false;
};

struct QueryOptions {
  bool has_kind = false;
  ActionKind kind = ActionKind::Invest;
  bool has_low = false;
  i64 low = 0;
  bool has_high = false;
  i64 high = 0;
  std::string status = "all";
  std::string mode = "id";
  i64 limit = 0;
};

struct StatsPacket {
  i64 count = 0;
  i64 sum = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 max = 0;
  i64 min = 0;
  i64 outliers = 0;
};

std::vector<Token> lex_split(const std::string &line);
void lex_args(const std::vector<Token> &tokens, std::string &command,
              std::unordered_map<std::string, std::string> &params);
bool lex_i64(const std::string &text, i64 &out);
i64 lex_idiv(i64 a, i64 b);
i64 lex_clamp(i64 value, i64 low, i64 high);
std::string lex_upper(const std::string &text);
std::string lex_lower(const std::string &text);

const char *dom_kind_name(ActionKind kind);
bool dom_kind_of(const std::string &text, ActionKind &out);
Company dom_create(i64 cash, i64 revenue, i64 opex);
i64 dom_revenue_rate(const Company &company);
i64 dom_profit_rate(const Company &company);
i64 dom_score(const Company &company);
i64 dom_margin_bp(const Company &company);
std::string dom_verdict(const Company &company);
std::string dom_status_label(const Company &company);
std::string dom_validate(const Company &company, ActionKind kind, i64 amount);
void dom_apply(Company &company, ActionKind kind, i64 amount);

class Registry {
 public:
  Action &add(ActionKind kind, i64 amount, i64 turn);
  const std::vector<Action> &items() const { return items_; }
  std::size_t count() const { return items_.size(); }
  std::size_t active_count() const;
  const Action *find(i64 id) const;
  std::vector<const Action *> active_items() const;
  i64 active_total() const;
  int void_last(std::size_t n);

 private:
  std::vector<Action> items_;
  i64 next_id_ = 1;
};

class Journal {
 public:
  void record(const Company &company);
  std::size_t depth() const { return snapshots_.size(); }
  bool can_undo(std::size_t n) const { return n >= 1 && n <= snapshots_.size(); }
  bool rollback(std::size_t n, Company &out);

 private:
  std::deque<Company> snapshots_;
};

class Engine {
 public:
  Engine() = default;
  bool ready() const { return ready_; }
  Status init(i64 cash, i64 revenue, i64 opex);
  Status act(const std::string &kind_text, i64 amount);
  Status step(i64 count);
  Status undo(i64 count);
  Status report();
  const Company &company() const { return company_; }
  const std::vector<std::string> &alerts() const { return alerts_; }
  Registry &registry() { return registry_; }
  const Registry &registry() const { return registry_; }
  const Journal &journal() const { return journal_; }
  i64 last_reverted() const { return last_reverted_; }
  i64 last_action_id() const { return last_action_id_; }

 private:
  Company company_{};
  Registry registry_;
  Journal journal_;
  bool ready_ = false;
  i64 last_reverted_ = 0;
  i64 last_action_id_ = 0;
  std::vector<std::string> alerts_;
};

const char *status_code(Status status);
std::vector<const Action *> srch_run(const Registry &registry,
                                     const QueryOptions &options,
                                     std::size_t &count_out);
StatsPacket met_compute(const Registry &registry);
std::size_t met_rank_index(std::size_t count, std::size_t numerator,
                           std::size_t denominator);
std::string fmt_err(const std::string &code);
std::string fmt_init(const Company &company);
std::string fmt_act(const Engine &engine);
std::string fmt_step(const Company &company);
std::string fmt_undo(const Engine &engine);
std::vector<std::string> fmt_report(const Engine &engine);
std::string fmt_stats(const StatsPacket &packet);
std::vector<std::string> fmt_query(const std::vector<const Action *> &rows,
                                   std::size_t count);
int handle_line(Engine &engine, const std::vector<Token> &tokens,
                std::vector<std::string> &lines);
int run_cli(std::istream &in, std::ostream &out);

}  // namespace engine

#endif
