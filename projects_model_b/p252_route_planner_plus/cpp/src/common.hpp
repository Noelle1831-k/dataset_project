#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError {
    std::string code;
    explicit CliError(const std::string &value) : code(value) {}
};

struct Parsed {
    std::vector<std::string> positionals;
    std::map<std::string, std::string> fields;
};

struct Route {
    std::string rid;
    std::string mode;
    i64 distance = 0;
    i64 traffic = 0;
    i64 cost = 0;
};

inline constexpr i64 DISTANCE_MAX = 10000000LL;
inline constexpr i64 COST_MAX = 1000000000LL;

std::vector<std::string> tokenize(const std::string &line);
i64 parse_uint(const std::string &raw, i64 low, i64 high);
std::string parse_identifier(const std::string &raw);
Parsed partition(const std::vector<std::string> &tokens);
void require_fields(const std::map<std::string, std::string> &fields,
                    const std::vector<std::string> &required);

std::string parse_mode(const std::string &raw);
Route build_route(const std::string &rid, const std::string &mode, i64 distance,
                  i64 traffic, i64 cost);
i64 travel_minutes(const Route &route);
i64 route_score(const Route &route);
std::string render_route(const Route &route, i64 rank = -1,
                         const std::string &head = "ROUTE");

class RouteRegistry {
public:
    bool has(const std::string &rid) const;
    const Route *get(const std::string &rid) const;
    void put(const Route &route);
    bool remove(const std::string &rid);
    std::vector<Route> routes() const;
    size_t count() const;
    std::map<std::string, i64> mode_counts() const;

private:
    std::unordered_map<std::string, Route> items_;
    std::vector<std::string> order_;
};

struct JournalEntry {
    std::string action;
    std::string rid;
    bool has_before = false;
    Route before;
};

class JournalLog {
public:
    void record(const std::string &action, const std::string &rid,
                const Route *before);
    size_t depth() const;
    i64 rollback(i64 steps, RouteRegistry &registry);

private:
    std::vector<JournalEntry> entries_;
};

struct ModeStats {
    std::string mode;
    i64 count = 0;
    i64 minutes = 0;
    i64 cost = 0;
};

struct Metrics {
    i64 count = 0;
    i64 minutes_total = 0;
    i64 minutes_mean = 0;
    i64 minutes_median = 0;
    i64 minutes_p95 = 0;
    i64 cost_total = 0;
    i64 score_min = 0;
    i64 score_max = 0;
    std::vector<ModeStats> by_mode;
};

Metrics summarize(const std::vector<Route> &routes);
std::string render_report(const std::vector<Route> &routes);

struct PlanResult {
    i64 eligible_count = 0;
    std::vector<Route> chosen;
};

PlanResult select_routes(const std::vector<Route> &routes, i64 budget,
                         const std::string &mode, i64 maxdistance,
                         i64 maxtraffic, i64 limit);
std::string render_plan(i64 eligible_count, const std::vector<Route> &chosen,
                        i64 budget);

class OperationEngine {
public:
    OperationEngine(RouteRegistry &registry, JournalLog &journal);
    std::string do_register(const Parsed &parsed);
    std::string do_update(const Parsed &parsed);
    std::string do_remove(const Parsed &parsed);
    std::string do_inspect(const Parsed &parsed);
    std::string do_plan(const Parsed &parsed);
    std::string do_rollback(const Parsed &parsed);
    std::string do_report(const Parsed &parsed);

private:
    std::string one_id(const Parsed &parsed) const;
    RouteRegistry &registry_;
    JournalLog &journal_;
};

std::pair<std::string, bool> process_line(OperationEngine &engine,
                                          const std::string &line);
int run_cli(std::istream &input, std::ostream &output);
}  // namespace engine
