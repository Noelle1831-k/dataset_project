#ifndef BLOCK_MATCHER_COMMON_HPP
#define BLOCK_MATCHER_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr int MIN_RUN = 3;
inline const std::string STATUS_ACTIVE = "ACTIVE";
inline const std::string STATUS_WON = "WON";
inline const std::string STATUS_LOST = "LOST";

struct CliError {
    std::string code;
    explicit CliError(const std::string &value) : code(value) {}
};

using Fields = std::map<std::string, std::string>;

std::vector<std::string> tokenize(const std::string &line);
Fields decode_fields(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::vector<std::string> require_fields(
    const Fields &fields, const std::vector<std::string> &names);
void require_no_fields(const std::vector<std::string> &tokens);

struct Stream {
    i64 state = 0;
    i64 next_value();
};

struct ResolveResult {
    i64 cleared = 0;
    i64 gain = 0;
    i64 combo = 0;
};

struct Snapshot {
    std::vector<int> grid;
    i64 rng_state = 0;
    int size = 0;
    int colors = 0;
    i64 moves_left = 0;
    i64 target = 0;
    i64 score = 0;
    i64 cleared = 0;
    i64 max_combo = 0;
    std::string status;
};

struct Entry {
    i64 turn = 0;
    int r1 = 0;
    int c1 = 0;
    int r2 = 0;
    int c2 = 0;
    i64 gain = 0;
    i64 combo = 0;
    i64 score = 0;
};

struct ColorRank {
    int color = 0;
    i64 count = 0;
};

struct SummaryState {
    std::string status;
    int size = 0;
    int colors = 0;
    i64 moves_left = 0;
    i64 score = 0;
    i64 cleared = 0;
    i64 target = 0;
};

class Board {
public:
    int size = 0;
    int colors = 0;
    std::vector<int> grid;
    Stream rng;

    Board(int board_size, int palette_size, i64 seed);
    static Board from_state(
        int board_size, int palette_size, i64 stream_state,
        const std::vector<int> &values);

    int index(int row, int col) const;
    int color_at(int row, int col) const;
    void swap_cells(int r1, int c1, int r2, int c2);
    std::set<int> find_matches() const;
    void collapse_and_refill(const std::set<int> &marked);
    ResolveResult resolve(bool scoring);
    void stabilize();
    Board clone() const;
};

class Repository {
public:
    std::unique_ptr<Board> board;
    i64 moves_left = 0;
    i64 target = 0;
    i64 score = 0;
    i64 cleared = 0;
    i64 max_combo = 0;
    std::string status = STATUS_ACTIVE;

    void reset(int size, int colors, i64 moves, i64 goal, i64 seed);
    bool has_game() const;
    bool in_bounds(int row, int col) const;
    bool adjacent(int r1, int c1, int r2, int c2) const;
    void adopt_board(const Board &replacement);
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    std::vector<i64> color_counts() const;
    std::vector<std::pair<int, int>> cells_for_color(int color) const;
    SummaryState summary_state() const;
};

class Journal {
public:
    std::vector<Snapshot> states;
    std::vector<Entry> entries;

    void clear();
    void push(const Snapshot &state, const Entry &entry);
    bool can_undo() const;
    Status pop(Snapshot &state, Entry &entry);
    i64 count() const;
    Status last(Entry &entry) const;
};

Entry build_entry(
    i64 turn, int r1, int c1, int r2, int c2,
    i64 gain, i64 combo, i64 score);
std::string render_last(const Entry &entry);

std::vector<std::pair<int, int>> select_color_cells(
    const Repository &repository, int color);
std::vector<ColorRank> rank_colors(const std::vector<i64> &counts);
std::string format_ranking(const std::vector<ColorRank> &pairs, std::size_t limit);
i64 nearest_percentile(const std::vector<i64> &values, int percent);
i64 median_value(const std::vector<i64> &values);

class Metrics {
public:
    explicit Metrics(const Repository &repository);

    std::vector<i64> counts() const;
    i64 mean_x100(const std::vector<i64> &values) const;
    i64 spread(const std::vector<i64> &values) const;
    std::string render() const;

private:
    const Repository &repository_;
};

class OperationEngine {
public:
    Repository repository;
    Journal journal;

    std::string initialize(const std::vector<std::string> &tokens);
    std::string swap(const std::vector<std::string> &tokens);
    std::string undo(const std::vector<std::string> &tokens);
    std::string filter_color(const std::vector<std::string> &tokens);
    std::string history(const std::vector<std::string> &tokens);
};

}  // namespace engine

#endif
