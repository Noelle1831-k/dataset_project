#ifndef P399_COMMON_HPP
#define P399_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, DupId, Capacity, Empty, JournalFull };

struct Session {
    int seq;
    int sets;
    int reps;
    int load;
    int rpe;
    i64 volume;
    i64 strain;
};

struct Plan {
    std::string id;
    std::string sport;
    std::string goal;
    int weeks;
    int weekly;
    std::vector<Session> sessions;
    i64 capacity() const;
};

const std::vector<std::string>& sports();
const std::vector<std::string>& goals();
const std::vector<std::string>& metrics();
bool is_sport(const std::string& value);
bool is_goal(const std::string& value);
bool is_metric(const std::string& value);
Plan make_plan(const std::string& id, const std::string& sport,
               const std::string& goal, int weeks, int weekly);
Session make_session(int seq, int sets, int reps, int load, int rpe);
std::string status_for(const Plan& plan);
std::string tip_for(const Plan& plan);

class Registry {
public:
    bool add(const Plan& plan);
    Plan* get(const std::string& id);
    const Plan* get(const std::string& id) const;
    bool remove(const std::string& id);
    std::vector<Plan*> all_plans();
    std::vector<Plan*> by_sport(const std::string& sport);
    std::size_t count() const;
    void clear();

private:
    std::unordered_map<std::string, Plan> items_;
};

struct JournalEntry {
    std::string action;
    std::string id;
    int previous_weekly;
    std::string previous_goal;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 2000);
    bool record(const std::string& action, const std::string& id,
                int previous_weekly = 0,
                const std::string& previous_goal = "");
    bool undo(Registry& registry, std::string& action, std::string& id);
    std::size_t depth() const;
    bool empty() const;

private:
    std::vector<JournalEntry> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> create(const std::string& id,
                                    const std::string& sport,
                                    const std::string& goal,
                                    int weeks, int weekly);
    std::vector<std::string> log(const std::string& id, int sets, int reps,
                                 int load, int rpe);
    std::vector<std::string> adjust(const std::string& id, int weekly,
                                    const std::string& goal);

private:
    Registry& registry_;
    Journal& journal_;
};

struct PlanTotals {
    int count;
    i64 volume;
    i64 strain;
    i64 average;
};

struct RankRow {
    const Plan* plan;
    i64 value;
};

PlanTotals plan_totals(const Plan& plan);
const Session* best_session(const Plan& plan);
std::vector<std::string> render_report(const Plan& plan);
std::vector<RankRow> rank_plans(Registry& registry, const std::string& sport,
                                const std::string& metric, int limit);
std::vector<std::string> render_rank(const std::string& sport,
                                     const std::string& metric,
                                     const std::vector<RankRow>& rows);
std::vector<const Session*> filter_sessions(const Plan& plan,
                                            i64 minimum_strain);
std::map<std::string, int> sport_summary(Registry& registry);

std::string uppercase(std::string text);
bool tokenize(const std::string& line, std::vector<std::string>& tokens);
bool parse_integer(const std::string& text, i64 low, i64 high, i64& out);
bool parse_id(const std::string& text, std::string& out);
bool parse_choice(const std::string& text,
                  const std::vector<std::string>& allowed,
                  std::string& out);
}  // namespace engine

#endif
