#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <optional>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <algorithm>

namespace engine {
using i64 = long long;

constexpr int MIN_SEATS = 1;
constexpr int MAX_SEATS = 1000;
constexpr int MAX_OCCUPIED = 1000;
constexpr i64 BASIS_POINTS = 10000;
constexpr i64 OVER_UTIL = 9000;
constexpr i64 UNDER_UTIL = 4000;

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(const std::string &code)
        : std::runtime_error(code), code_(code) {}
    const std::string &code() const { return code_; }
private:
    std::string code_;
};

struct Workspace {
    std::string wid;
    std::string zone;
    int seats;
    int occupied;
};

struct Totals {
    std::size_t count;
    i64 seats;
    i64 occupied;
};

struct FilterCriteria {
    std::optional<std::string> zone;
    std::optional<i64> min_util;
    std::optional<i64> max_util;
    std::optional<i64> min_seats;
    std::optional<i64> max_seats;
};

struct JournalEntry {
    std::string wid;
    bool has_before;
    Workspace before;
    std::string action;
};

struct HandleResult {
    std::vector<std::string> lines;
    bool stop;
};

class Registry {
public:
    std::size_t size() const;
    bool contains(const std::string &wid) const;
    Workspace get(const std::string &wid) const;
    Workspace add(const Workspace &workspace);
    Workspace replace(const Workspace &workspace);
    Workspace remove(const std::string &wid);
    std::vector<Workspace> ordered() const;
    Totals totals() const;
private:
    std::unordered_map<std::string, Workspace> items_;
};

class JournalLog {
public:
    void record(const std::string &wid, const Workspace *before, const std::string &action);
    std::size_t remaining() const;
    JournalEntry pop();
    std::vector<JournalEntry> tail(std::size_t limit) const;
    void clear();
private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Workspace register_workspace(const std::string &wid, const std::string &zone,
                                 const std::string &seats_token,
                                 const std::string &occupied_token);
    Workspace update_workspace(const std::string &wid,
                               const std::map<std::string, std::string> &fields);
    Workspace remove_workspace(const std::string &wid);
    std::size_t rollback(std::size_t steps);
    std::size_t journal_remaining() const;
private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_identifier(const std::string &value);
i64 parse_int(const std::string &token);
i64 parse_int(const std::string &token, i64 low, i64 high);
std::map<std::string, std::string> parse_key_values(const std::vector<std::string> &tokens);
void ensure_arity(std::size_t count, std::size_t minimum, std::size_t maximum);

i64 utilization_bps(const Workspace &workspace);
Workspace create_workspace(const std::string &wid, const std::string &zone, int seats, int occupied);
int checked_seats(i64 value);
int checked_occupied(i64 value, int seats);
std::string render_workspace(const Workspace &workspace);

std::vector<Workspace> filter_workspaces(const std::vector<Workspace> &records,
                                         const FilterCriteria &criteria);
std::vector<Workspace> leaderboard(const std::vector<Workspace> &records, std::size_t limit);
FilterCriteria validate_criteria(const std::map<std::string, std::string> &fields);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const std::vector<Workspace> &records);
    i64 mean_bps() const;
    i64 median_bps() const;
    i64 p90_bps() const;
    std::pair<i64, i64> alerts() const;
    std::string render_report(const Totals &totals) const;
private:
    std::vector<i64> values_;
};

HandleResult handle_line(const std::string &line, Registry &registry, OperationEngine &engine);
}
