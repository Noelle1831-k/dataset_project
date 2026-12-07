#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };
constexpr i64 kBoardSize = 8;

struct ProtocolError {
    Status status;
    std::string code;
};

[[noreturn]] void fail(const std::string &code, Status status = Status::Ok);

struct Run {
    i64 id = 0;
    i64 level = 0;
    i64 target = 0;
    i64 score = 0;
    i64 lines = 0;
    i64 moves = 0;
    i64 combo = 0;
    std::string status = "active";
    std::vector<std::string> hand;
    i64 next_index = 0;
    std::vector<std::vector<int>> board;
    std::vector<i64> move_scores;
};

struct Snapshot {
    i64 run_id = 0;
    std::vector<std::vector<int>> board;
    i64 score = 0;
    i64 lines = 0;
    i64 moves = 0;
    i64 combo = 0;
    std::string status;
    std::vector<std::string> hand;
    i64 next_index = 0;
    std::vector<i64> move_scores;
};

class Registry {
public:
    Run *create(i64 level, i64 target);
    Run *get(i64 id);
    Run *active();
    i64 abandon_active();
    std::vector<Run *> ordered();
    std::size_t total() const;
    std::size_t status_count(const std::string &status) const;
    Status probe(i64 id) const;

private:
    std::map<i64, Run> runs_;
    i64 active_id_ = -1;
    i64 next_id_ = 1;
};

class Journal {
public:
    void reset();
    void capture(const Run &run);
    i64 rollback(Run &run, i64 count);
    std::size_t depth() const;

private:
    std::vector<Snapshot> stack_;
    std::size_t limit_ = 80;
};

bool lex_line(const std::string &raw, std::string &command, Args &args,
              std::string &error);
void ensure_keys(const Args &args, const std::vector<std::string> &allowed);
i64 require_int(const Args &args, const std::string &key, i64 low, i64 high);
std::optional<i64> optional_int(const Args &args, const std::string &key,
                                i64 low = std::numeric_limits<i64>::min(),
                                i64 high = std::numeric_limits<i64>::max());
std::optional<std::string> optional_enum(const Args &args, const std::string &key,
                                         const std::vector<std::string> &choices);

const std::vector<std::string> &shape_pool();
const std::vector<std::pair<int, int>> &shape_cells(const std::string &shape);
Run make_run(i64 id, i64 level, i64 target);
bool fits(const Run &run, const std::string &shape, i64 row, i64 col);
bool any_placement(const Run &run);
int clear_lines(Run &run);
void advance_hand(Run &run, i64 slot);

std::vector<std::string> init_game(Registry &registry, Journal &journal,
                                   const Args &args);
std::vector<std::string> place_block(Registry &registry, Journal &journal,
                                     const Args &args);
std::vector<std::string> undo_moves(Registry &registry, Journal &journal,
                                    const Args &args);

std::vector<std::string> query_runs(Registry &registry, const Args &args);
std::vector<Run *> leaderboard(Registry &registry, std::optional<i64> level,
                               i64 limit);

std::vector<std::string> stats(Registry &registry, const Args &args);
std::vector<std::string> render_state(const Run &run);
} // namespace engine
