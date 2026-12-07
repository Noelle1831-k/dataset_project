#pragma once

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct InputError : std::exception {
    explicit InputError(std::string value) : code(std::move(value)) {}
    const char *what() const noexcept override { return code.c_str(); }
    std::string code;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
};

bool parse_line(const std::string &text, ParsedLine &out);
void require_exact(const std::map<std::string, std::string> &args,
                   std::initializer_list<const char *> required);
void reject_args(const std::map<std::string, std::string> &args);
i64 parse_int_strict(const std::string &text, i64 low, i64 high);
i64 int_arg(const std::map<std::string, std::string> &args,
            const std::string &key, i64 low, i64 high);
bool valid_id(const std::string &text);
std::string id_arg(const std::map<std::string, std::string> &args,
                   const std::string &key = "id");

enum class Status { Staged, Played };
enum class Kind { Tile, Bonus, Trap };

int kind_multiplier(Kind kind);
std::string kind_text(Kind kind);
std::string status_text(Status status);
int status_code(Status status);
Kind parse_kind_text(const std::string &text);

struct Piece {
    std::string id;
    int x = 0;
    int y = 0;
    int value = 0;
    int cost = 0;
    Kind kind = Kind::Tile;
    Status status = Status::Staged;
    int played_tick = 0;
};

i64 points_for(const Piece &piece);
Piece make_piece(const std::string &id, int x, int y, int value, int cost,
                 Kind kind);
void check_invariants(const Piece &piece, int rows, int cols);

struct Registry {
    int rows = 0;
    int cols = 0;
    std::vector<Piece> items;
    std::unordered_map<std::string, std::size_t> id_index;
    std::map<std::pair<int, int>, std::string> cells;

    void reset(int next_rows, int next_cols);
    void add(const Piece &piece);
    Piece *find(const std::string &id);
    const Piece *find(const std::string &id) const;
    std::vector<Piece> &all();
    const std::vector<Piece> &all() const;
    bool cell_owner(int x, int y, std::string &owner) const;
    void reserve(Piece &piece);
    void release(Piece &piece);
    std::size_t status_count(Status status) const;
    std::size_t played_count() const;
};

struct Snapshot {
    std::string piece_id;
    i64 budget_remaining = 0;
    i64 score = 0;
    int moves = 0;
};

struct JournalLog {
    std::deque<Snapshot> snapshots;
    std::vector<std::string> events;

    void reset();
    void record(const std::string &action, const std::string &piece_id,
                int tick);
    void push(const Snapshot &snapshot);
    bool pop(Snapshot &out);
    std::size_t depth() const;
};

struct Engine {
    Registry registry;
    JournalLog journal;
    bool initialized = false;
    int rows = 0;
    int cols = 0;
    i64 budget = 0;
    i64 remaining = 0;
    i64 goal = 0;
    i64 score = 0;
    int moves = 0;

    void ready() const;
    std::vector<std::string> init(const std::map<std::string, std::string> &args);
    std::vector<std::string> add(const std::map<std::string, std::string> &args);
    std::vector<std::string> play(const std::map<std::string, std::string> &args);
    std::vector<std::string> undo(const std::map<std::string, std::string> &args);
    std::vector<std::string> evaluate(const std::map<std::string, std::string> &args);
    std::vector<std::string> query(const std::map<std::string, std::string> &args);
    std::vector<std::string> stats(const std::map<std::string, std::string> &args);
};

struct EvalResult {
    i64 score = 0;
    i64 coverage_bp = 0;
    i64 progress_bp = 0;
    i64 budget_used = 0;
    int moves = 0;
    int goal_met = 0;
};

struct StatsResult {
    std::size_t pieces = 0;
    std::size_t staged = 0;
    std::size_t played = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 score = 0;
    i64 coverage_bp = 0;
};

i64 coverage_basis_points(std::size_t played, i64 cells);
EvalResult evaluate_state(const Engine &engine);
std::string format_eval(const EvalResult &result);
i64 median_value(const std::vector<i64> &values);
i64 percentile_value(const std::vector<i64> &values, int percentile);
StatsResult stats_state(const Engine &engine);
std::string format_stats(const StatsResult &result);

enum class SortField { Id, X, Y, Value, Cost, Points, Status };

struct QueryOptions {
    bool kind_any = true;
    Kind kind = Kind::Tile;
    bool status_any = true;
    Status status = Status::Staged;
    i64 min_value = 0;
    SortField field = SortField::Id;
    bool descending = false;
    int limit = -1;
};

QueryOptions parse_query(const std::map<std::string, std::string> &args);
std::vector<const Piece *> run_query(
    const Registry &registry,
    const std::map<std::string, std::string> &args);

}  // namespace engine
