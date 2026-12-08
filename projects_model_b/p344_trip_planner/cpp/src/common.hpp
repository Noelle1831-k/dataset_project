#ifndef TRIP_PLANNER_COMMON_HPP
#define TRIP_PLANNER_COMMON_HPP
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Exists, Syntax, Command };
extern const std::vector<std::string> MODES;
i64 mode_penalty(const std::string& mode);
struct Route {
    std::string id, origin, destination, mode;
    i64 distance = 0, duration = 0, cost = 0, transfers = 0;
    i64 score() const;
};
struct RouteUpdate {
    bool has_distance = false, has_duration = false, has_cost = false;
    bool has_transfers = false, has_mode = false;
    i64 distance = 0, duration = 0, cost = 0, transfers = 0;
    std::string mode;
    bool empty() const;
};
std::vector<std::string> lex_split(const std::string& line);
bool lex_identifier(const std::string& token);
Status lex_integer(const std::string& text, i64 low, i64 high, i64& out);
Status parse_route(const std::vector<std::string>& tokens, Route& out);
Status parse_update(const std::vector<std::string>& tokens, std::string& id, RouteUpdate& out);
Route apply_update(const Route& route, const RouteUpdate& fields);
class Registry {
public:
    bool contains(const std::string& id) const;
    const Route* find(const std::string& id) const;
    void put(const Route& route);
    bool remove(const std::string& id);
    std::vector<Route> values() const;
    std::size_t count() const;
    i64 total_cost() const;
    i64 total_duration() const;
    i64 max_distance() const;
private:
    std::unordered_map<std::string, Route> items_;
};
struct JournalEntry {
    bool had_before = false;
    Route before, after;
};
class JournalLog {
public:
    void record(bool had_before, const Route& before, const Route& after);
    std::size_t size() const;
    i64 rollback(Registry& registry, i64 steps);
private:
    std::deque<JournalEntry> entries_;
};
class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    std::string register_route(const std::vector<std::string>& args);
    std::string update_route(const std::vector<std::string>& args);
    std::string remove_route(const std::vector<std::string>& args);
    std::string rollback(const std::vector<std::string>& args);
};
std::vector<std::string> filter_routes(const Registry& registry,
                                       const std::vector<std::string>& args);
std::vector<std::string> plan_trip(const Registry& registry,
                                   const std::vector<std::string>& args);
std::string render_route(const Route& route);
std::string render_plan(i64 rank, const Route& route);
i64 median(std::vector<i64> values);
std::string build_report(const Registry& registry);
std::vector<std::string> dispatch(OperationEngine& engine, const std::string& command,
                                  const std::vector<std::string>& args);
}
#endif
