#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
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
    Duplicate,
    BadMode,
    Bounds,
    Field,
    Version,
    NoRoute,
    Syntax,
};

struct Route {
    std::string id;
    std::string src;
    std::string dst;
    std::string mode;
    i64 minutes = 0;
    i64 km = 0;
    i64 cost = 0;
    i64 safety = 0;
};

struct FilterResult {
    Status status = Status::Ok;
    std::size_t matched = 0;
    std::vector<Route> shown;
};

struct PlanResult {
    Status status = Status::Ok;
    std::vector<Route> legs;
};

struct Stats {
    i64 count = 0;
    i64 total_minutes = 0;
    i64 total_km = 0;
    i64 total_cost = 0;
    i64 mean_minutes = 0;
    i64 median_minutes = 0;
    i64 p90_minutes = 0;
    i64 min_minutes = 0;
    i64 max_minutes = 0;
};

const std::vector<std::string> &supported_modes();
bool valid_mode(const std::string &mode);
bool field_limits(const std::string &field, i64 &low, i64 &high);

std::string trim_text(const std::string &line);
std::string upper_text(std::string text);
std::vector<std::string> tokenize(const std::string &line);
bool parse_pairs(const std::vector<std::string> &tokens,
                 std::map<std::string, std::string> &pairs);
bool parse_uint(const std::string &text, i64 low, i64 high, i64 &out);
bool parse_uint(const std::string &text, i64 low, i64 &out);
bool valid_name(const std::string &text, std::size_t low = 1,
                std::size_t high = 20);
std::string err_text(Status status);

Route build_route(const std::string &id, const std::string &src,
                  const std::string &dst, const std::string &mode,
                  i64 minutes, i64 km, i64 cost, i64 safety, Status &status);
Route replace_number(const Route &route, const std::string &field,
                     i64 value, Status &status);
Route replace_mode(const Route &route, const std::string &mode,
                   Status &status);

class Registry {
public:
    Status add(const Route &route);
    const Route *find(const std::string &id) const;
    Route *find_mut(const std::string &id);
    Status replace_existing(const Route &route);
    Status remove(const std::string &id);
    void replace_all(const std::map<std::string, Route> &routes);
    const std::map<std::string, Route> &routes() const;
    std::size_t count() const;
    std::vector<std::string> places() const;

private:
    std::map<std::string, Route> routes_;
};

class Journal {
public:
    void record_add(const Route &route);
    void record_update(const Route &route);
    void record_remove(const std::string &id);
    std::size_t version() const;
    Status restore(Registry &registry, i64 target);
    std::string last_operation() const;

private:
    struct Entry {
        std::string op;
        Route route;
        std::string id;
    };
    std::vector<Entry> entries_;
};

class Operations {
public:
    explicit Operations(Registry &registry);
    std::vector<std::string> add(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> update(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> remove(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> plan(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> filter(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &pairs);

private:
    Registry &registry_;
    Journal journal_;
};

FilterResult filter_routes(const std::map<std::string, Route> &routes,
                           const std::map<std::string, std::string> &query);
PlanResult plan_path(const std::map<std::string, Route> &routes,
                     const std::string &src, const std::string &dst,
                     const std::string &mode, bool use_mode);

Stats evaluate_metrics(const std::vector<Route> &routes);
std::string render_route(const std::string &prefix, const Route &route);
std::string render_stats(const std::vector<Route> &routes);
std::vector<std::string> render_plan(const std::string &src,
                                     const std::string &dst,
                                     const std::vector<Route> &legs);

}  // namespace engine
