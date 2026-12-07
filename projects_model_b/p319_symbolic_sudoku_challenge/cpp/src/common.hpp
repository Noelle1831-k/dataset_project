#ifndef SUDOKU_COMMON_HPP
#define SUDOKU_COMMON_HPP

#include <array>
#include <algorithm>
#include <cstdio>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Grid = std::array<int, 81>;
enum class Status { Ok, Progress, Solved, Conflict, Empty };

const char *status_text(Status status);

struct Cell {
    int row;
    int col;
    int value;
    bool given;
};

struct Request {
    std::string command;
    std::map<std::string, int> numbers;
    std::string difficulty = "EASY";
    bool has_difficulty = false;
};

class EngineError : public std::exception {
public:
    explicit EngineError(std::string code_value) : code(std::move(code_value)) {}
    const char *what() const noexcept override { return code.c_str(); }
    std::string code;
};

class Registry {
public:
    Registry();
    void load_cells(const std::vector<Cell> &cells);
    void restore_grid(const Grid &grid);
    void assign(int row, int col, int value);
    void clear_cell(int row, int col);
    int value_at(int row, int col) const;
    bool is_given(int row, int col) const;
    bool occupied(int row, int col) const;
    bool would_conflict(int row, int col, int value) const;
    std::vector<int> candidate_values(int row, int col) const;
    int filled() const;
    int conflict_units() const;
    const Grid &cells() const { return grid_; }

private:
    void rebuild();
    void adjust(int index, int value, int delta);
    Grid grid_;
    std::array<bool, 81> givens_;
    std::array<std::array<int, 10>, 9> row_counts_;
    std::array<std::array<int, 10>, 9> col_counts_;
    std::array<std::array<int, 10>, 9> box_counts_;
};

struct Snapshot {
    Grid grid;
    int moves;
    int hints;
    int undos;
};

class JournalLog {
public:
    void record(const Registry &registry, int moves, int hints, int undos);
    std::optional<Snapshot> pop();
    void clear();
    int size() const;
    bool empty() const;
    const Snapshot *latest() const;
private:
    std::vector<Snapshot> entries_;
};

struct Hint {
    int row;
    int col;
    int value;
    int candidates;
};

class Engine {
public:
    Engine();
    std::string init(const Request &request);
    std::string place(const Request &request);
    std::string remove(const Request &request);
    std::string hint(const Request &request);
    std::string undo(const Request &request);
    std::string check(const Request &request);
    std::string stats(const Request &request);
private:
    void init_state(const std::string &difficulty);
    Snapshot counters() const;
    void restore_counters(const Snapshot &snapshot);
    Registry registry_;
    JournalLog journal_;
    std::string difficulty_;
    int moves_;
    int hint_count_;
    int undos_;
};

std::vector<Cell> build_cells(const std::string &difficulty);
Request parse_request(const std::string &line);
std::optional<Hint> best_hint(const Registry &registry);
int total_candidates(const Registry &registry);
std::vector<Hint> rank_empty_cells(const Registry &registry);
int progress_percent(int filled);
int calculate_score(int filled, const std::string &difficulty, int moves,
                    int hints, int undos, bool solved);
std::string format_check(const char *status, int filled, int errors, int candidates, int score);
std::string format_stats(const std::string &difficulty, int filled, int errors, int candidates,
                         int moves, int hints, int undos, int score, bool solved);

}  // namespace engine

#endif
