#pragma once

#include <array>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr int MAX_ROWS = 12;
constexpr int MAX_COLS = 12;
constexpr int MAX_PLAYERS = 6;
constexpr int MIN_SIDE = 2;
constexpr int MAX_SIDE = 12;
constexpr i64 MAX_TARGET = 1000;

class CliError : public std::runtime_error {
public:
    explicit CliError(std::string value) : std::runtime_error(value), code(std::move(value)) {}
    std::string code;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Placement {
    int player = 0;
    std::string tile;
    int row = 0;
    int col = 0;
    i64 points = 0;
};

struct PlayerState {
    int pid = 0;
    i64 score = 0;
    int placements = 0;
    i64 best = 0;
    std::map<std::string, int> tiles;
};

struct Cell {
    bool occupied = false;
    Placement placement;
};

struct Snapshot {
    bool initialized = false;
    int rows = 0;
    int cols = 0;
    int player_count = 0;
    i64 target = 0;
    int turn = 1;
    std::array<std::array<Cell, MAX_COLS>, MAX_ROWS> board{};
    std::unordered_map<int, PlayerState> players;
    i64 placements = 0;
    i64 removals = 0;
    i64 rollbacks = 0;
    std::array<i64, 5> tile_counts{};
};

struct JournalEntry {
    std::string action;
    std::string detail;
    Snapshot before;
};

class Registry {
public:
    bool initialized = false;
    int rows = 0;
    int cols = 0;
    int player_count = 0;
    i64 target = 0;
    int turn = 1;

    void initialize(int new_rows, int new_cols, int players, i64 new_target);
    void ensure_ready() const;
    int filled() const;
    PlayerState &player(int pid);
    const PlayerState &player(int pid) const;
    const Placement *cell(int row, int col) const;
    std::vector<Placement> adjacent(int row, int col) const;
    int run_length(int row, int col, int dr, int dc, const std::string &tile) const;
    void add_placement(const Placement &placement);
    Placement drop_placement(int row, int col);
    Snapshot snapshot() const;
    void restore(const Snapshot &image);
    void note_rollback();
    i64 tile_count(int index) const;

private:
    std::array<std::array<Cell, MAX_COLS>, MAX_ROWS> board_{};
    std::unordered_map<int, PlayerState> players_;
    i64 placements_ = 0;
    i64 removals_ = 0;
    i64 rollbacks_ = 0;
    std::array<i64, 5> tile_counts_{};
};

class JournalLog {
public:
    void record(const Registry &registry, const std::string &action, const std::string &detail);
    i64 count() const;
    i64 rollback(Registry &registry, i64 steps);
    std::string last_action() const;
    void clear();

private:
    std::vector<JournalEntry> entries_;
};

struct PlaceResult {
    Placement placement;
    i64 score = 0;
    int turn = 1;
    int filled = 0;
};

struct RemoveResult {
    Placement placement;
    i64 score = 0;
    int filled = 0;
};

struct RollbackResult {
    i64 steps = 0;
    i64 entries = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    PlaceResult place(const ParsedLine &line);
    RemoveResult remove(const ParsedLine &line);
    RollbackResult rollback(const ParsedLine &line);

private:
    Registry &registry_;
    JournalLog &journal_;
};

struct MetricsSummary {
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 best = 0;
    std::string tiles;
};

// lexer.cpp
ParsedLine parse_line(const std::string &line);
bool has_field(const ParsedLine &line, const std::string &key);
i64 decode_int(const ParsedLine &line, const std::string &key, bool required, i64 fallback = 0);
void allow_only(const ParsedLine &line, std::initializer_list<const char *> allowed);
void require_keys(const ParsedLine &line, std::initializer_list<const char *> required);
void in_range(i64 value, i64 low, i64 high);

// domain.cpp
extern const std::array<std::string, 5> TILE_ORDER;
std::string normalize_tile(const std::string &raw);
i64 base_points(const std::string &tile);
int tile_index(const std::string &tile);
std::string tile_text(const std::map<std::string, int> &tiles);
i64 adjacency_points(const std::string &tile, const std::vector<Placement> &adjacent);
i64 pattern_points(int horizontal, int vertical);
i64 placement_points(const std::string &tile, const std::vector<Placement> &adjacent,
                     int horizontal, int vertical);

// search.cpp
std::vector<const PlayerState *> ranking(const Registry &registry);
std::vector<Placement> occupied_cells(const Registry &registry);
std::string render_cell(const Placement *placement);
std::vector<std::string> leaderboard_lines(const Registry &registry);

// metrics.cpp
i64 score_median(std::vector<i64> values);
MetricsSummary calculate_metrics(const Registry &registry);
std::string player_tiles(const Registry &registry, int pid);
std::string format_board_header(const Registry &registry);
std::string format_metrics(const Registry &registry);
std::string format_player(const Registry &registry, int pid);

} // namespace engine
