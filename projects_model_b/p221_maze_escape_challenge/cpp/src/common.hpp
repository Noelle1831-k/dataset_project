#ifndef MAZE_COMMON_HPP
#define MAZE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class TileState { Wall, Floor, Trap, Exit };

struct ProtoError {
    std::string code;
};

struct Parsed {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Saved {
    int pos_r = 0;
    int pos_c = 0;
    int energy = 0;
    int steps = 0;
    int traps = 0;
    std::string status;
};

struct Run {
    int run_id = 0;
    int level = 0;
    int height = 0;
    int width = 0;
    int budget = 0;
    int pos_r = 0;
    int pos_c = 0;
    int energy = 0;
    int steps = 0;
    int traps = 0;
    std::string status;
};

[[noreturn]] void fail(const std::string &code);

Parsed parse_line(const std::string &line);
i64 parse_integer(const std::string &value, i64 low, i64 high);
std::pair<int, int> parse_cell(const std::string &value, int height, int width);
std::string parse_direction(const std::string &value);
void require_keys(const std::map<std::string, std::string> &fields,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &optional = {});

int level_height(int level);
int level_width(int level);
Run create_run(int run_id, int level, int budget);
bool in_bounds(const Run &run, int row, int col);
std::string tile_type(const Run &run, int row, int col);
Saved snapshot(const Run &run);
void restore(Run &run, const Saved &saved);

class Registry {
public:
    Run &create(int level, int budget);
    Run *get(int run_id);
    Run &require(int run_id);
    std::vector<Run *> all_runs();
    std::map<std::string, int> status_counts() const;
    std::vector<Run *> lookup_many(const std::vector<int> &run_ids);
    int count() const;
private:
    std::map<int, Run> runs_;
    int next_id_ = 1;
};

class Journal {
public:
    void record(int run_id, const Saved &saved);
    int depth(int run_id) const;
    bool can_revert(int run_id, int count) const;
    std::vector<Saved> revert(int run_id, int count);
    int total_records() const;
private:
    std::map<int, std::vector<Saved>> stacks_;
    int records_ = 0;
};

i64 score_run(const Run &run);
i64 mean_value(const std::vector<i64> &values);
i64 median_value(std::vector<i64> values);
i64 percentile(std::vector<i64> values, int percent);
int count_outliers(const std::vector<i64> &values, i64 median_steps);
std::string format_ranking(const std::vector<std::pair<i64, Run *>> &ranked);

namespace search {
std::vector<Run *> filter_runs(const std::vector<Run *> &runs,
                               const std::function<bool(const Run *)> &predicate);
std::vector<Run *> by_status(const std::vector<Run *> &runs, const std::string &status);
std::vector<Run *> scan_range(const std::vector<Run *> &runs, int low_steps, int high_steps);
std::vector<std::pair<i64, Run *>> rank_runs(const std::vector<Run *> &runs, int limit);
}  // namespace search

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string init(int level, int budget);
    std::string move(int run_id, const std::string &direction);
    std::string undo(int run_id, int count);
    std::string inspect(int run_id, int row, int col, bool has_cell);
    std::string score(int run_id);
    std::string stats();
    Registry &registry();
private:
    Run &find(int run_id);
    Registry &registry_;
    Journal &journal_;
};
}  // namespace engine

#endif
