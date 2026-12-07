#pragma once

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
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

using i64 = long long;

namespace engine {

enum class Status { Ok, BadArg, NotFound, Empty };

struct Result {
    bool ok;
    std::vector<std::string> lines;
};

inline Result failure(const std::string &code) {
    return Result{false, {"ERR " + code}};
}

inline Result success(std::vector<std::string> lines) {
    return Result{true, std::move(lines)};
}

using KeyValues = std::map<std::string, std::string>;

bool is_blank(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool split_command(const std::vector<std::string> &tokens,
                   std::string &command, std::vector<std::string> &args);
bool parse_keyvals(const std::vector<std::string> &args, KeyValues &kv);
bool parse_int(const std::string &raw, i64 low, i64 high, i64 &out);
bool parse_choice(const std::string &raw,
                  const std::vector<std::string> &allowed, std::string &out);
bool has_key(const KeyValues &kv, const std::string &key);
bool reject_unknown_keys(const KeyValues &kv,
                         const std::vector<std::string> &allowed);
bool is_exit_word(const std::string &word);
bool is_command(const std::string &word);

constexpr i64 LEVEL_MIN = 1;
constexpr i64 LEVEL_MAX = 9;
constexpr i64 MIN_SIZE = 3;
constexpr i64 MAX_SIZE = 21;
constexpr int DEFAULT_LEVEL = 1;
constexpr int DEFAULT_SIZE = 9;

enum class CellKind { Open, Wall, Star };

struct Delta {
    int dr;
    int dc;
};

struct Grid {
    int rows = 0;
    int cols = 0;
    std::vector<CellKind> cells;
    CellKind at(int row, int col) const;
};

inline const std::vector<std::string> KINDS = {"star", "wall", "open"};
inline const std::vector<std::string> SORTS = {"dist", "row", "col"};

bool in_bounds(int rows, int cols, int row, int col);
bool direction_delta(const std::string &direction, Delta &out);
bool is_wall_cell(i64 level, int row, int col);
bool is_star_cell(i64 level, int row, int col);
std::pair<int, int> exit_cell(int rows, int cols);
i64 manhattan(int from_row, int from_col, int to_row, int to_col);
Grid build_grid(i64 level, int rows, int cols);
Status validate_board(i64 level, i64 rows, i64 cols);

struct StarCell {
    int row = 0;
    int col = 0;
};

struct Registry {
    bool ready = false;
    int level = 0;
    int rows = 0;
    int cols = 0;
    Grid grid;
    i64 wall_total = 0;
    i64 star_total = 0;
    std::vector<StarCell> remaining;
    int row = 0;
    int col = 0;
    i64 steps = 0;
    i64 stars = 0;
    bool finished = false;
    i64 moves = 0;
    i64 collects = 0;
    i64 undos = 0;
    std::vector<i64> collected_distances;

    void reset(int level_value, int rows_value, int cols_value);
    bool is_wall(int row_value, int col_value) const;
    bool has_star(int row_value, int col_value) const;
    bool take_star(int row_value, int col_value);
    void put_star(int row_value, int col_value);
};

enum class EventKind { Move, Collect };

struct Event {
    EventKind kind = EventKind::Move;
    int row = 0;
    int col = 0;
    i64 steps = 0;
    i64 stars = 0;
    bool finished = false;
    i64 distance = 0;
};

struct JournalLog {
    std::vector<Event> events;
    void clear();
    std::size_t size() const;
    void record_move(int row_value, int col_value, i64 steps_value,
                     bool finished_value);
    void record_collect(int row_value, int col_value, i64 stars_value,
                        i64 distance_value);
    bool pop_last(Event &out);
};

struct OperationEngine {
    Registry registry;
    JournalLog journal;
    Result handle_init(const KeyValues &kv);
    Result handle_move(const KeyValues &kv);
    Result handle_collect(const KeyValues &kv);
    Result handle_undo(const KeyValues &kv);
    void replay(const Event &entry);
};

Result run_query(const Registry &registry, const KeyValues &kv);
i64 mean_of(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &values);
i64 percentile_of(const std::vector<i64> &values, i64 pct);

struct ScoreParts {
    i64 base;
    i64 bonus;
    i64 total;
};

ScoreParts evaluate_score(const Registry &registry);
std::vector<std::string> render_state(const Registry &registry);
std::vector<std::string> render_score(const Registry &registry);
std::vector<std::string> render_stats(const Registry &registry);

}  // namespace engine
