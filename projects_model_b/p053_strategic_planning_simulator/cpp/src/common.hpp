#ifndef STRATEGIC_COMMON_HPP
#define STRATEGIC_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

struct Error {
    std::string code;
    explicit Error(std::string value) : code(std::move(value)) {}
};

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct Plan {
    std::string pid;
    std::string sector;
    i64 priority = 0;
    i64 cost = 0;
    i64 progress = 0;
    i64 spent = 0;
};

struct ParsedLine {
    std::string command;
    std::vector<std::string> parts;
};

namespace lexer {
std::optional<ParsedLine> parse_line(const std::string& raw);
i64 decode_int(const std::string& text, i64 low, i64 high);
std::map<std::string, std::string> parse_args(const std::vector<std::string>& parts,
                                              const std::vector<std::string>& allowed);
}

namespace domain {
bool valid_token(const std::string& text, std::size_t limit);
bool valid_sector(const std::string& sector);
std::string plan_status(const Plan& plan);
i64 ratio_bp(const Plan& plan);
i64 score_plan(const Plan& plan);
std::string grade_for(i64 score);
i64 effective_gain(i64 amount, const std::string& sector);
}

struct Registry {
    std::unordered_map<std::string, Plan> plans;
    void add(const Plan& plan);
    Plan* get(const std::string& pid);
    bool contains(const std::string& pid) const;
    std::size_t size() const;
    std::vector<Plan*> ordered();
    std::size_t completed_count() const;
    i64 total_spent() const;
};

struct Transaction {
    std::string pid;
    i64 progress_before = 0;
    i64 spent_before = 0;
    i64 budget_before = 0;
    i64 turn_before = 0;
    i64 amount = 0;
};

struct Journal {
    std::deque<Transaction> entries;
    void record(const Transaction& transaction);
    std::size_t depth() const;
    Transaction pop_last();
    void clear();
    std::vector<std::string> snapshot_ids(std::size_t count) const;
};

namespace metrics {
i64 median(std::vector<i64> values);
i64 percentile(std::vector<i64> values, i64 percent);
struct Rollup { i64 mean = 0; i64 median = 0; i64 p90 = 0; };
Rollup score_rollup(const std::vector<Plan*>& plans);
std::string render_score(const Plan& plan);
std::string render_state(const Plan& plan);
}

namespace search {
std::vector<Plan*> filter_plans(const std::vector<Plan*>& plans,
                                const std::string& sector, i64 minimum);
std::vector<Plan*> sort_plans(const std::vector<Plan*>& plans,
                              const std::string& mode);
std::vector<Plan*> top_k(const std::vector<Plan*>& plans, i64 limit);
struct RankResult { std::vector<Plan*> matched; std::vector<Plan*> shown; };
RankResult rank_plans(const std::vector<Plan*>& plans, const std::string& sector,
                      i64 minimum, const std::string& mode, i64 limit);
}

struct Scenario {
    bool initialized = false;
    std::string name;
    i64 budget = 0;
    i64 target = 0;
    i64 turn = 0;
    Registry registry;
    Journal journal;
};

class OperationEngine {
public:
    Scenario state;
    std::string init(const std::string& name, i64 budget, i64 target);
    std::string register_plan(const std::string& pid, const std::string& sector,
                              i64 priority, i64 cost);
    std::string act(const std::string& pid, i64 amount);
    std::string undo(i64 steps);
};

int run();
}
#endif
