#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <functional>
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
using Pos = std::pair<int, int>;

constexpr int MIN_SIZE = 3;
constexpr int MAX_SIZE = 25;
constexpr int MAX_BLOCKS = 120;
constexpr int MAX_UNDO = 10;
constexpr int MAX_RADIUS = 50;
constexpr int MAX_TOP = 20;
constexpr int INT_LIMIT = 2147483647;

enum class Status { Ok, BadArg, NotFound, Empty };

std::vector<std::string> tokenize_line(const std::string& line);
Status decode_int(const std::string& text, i64 lo, i64 hi, i64& out);
Status decode_pair(const std::string& text, i64 lo, i64 hi, Pos& out);
bool parse_kv(const std::vector<std::string>& tokens, const std::vector<std::string>& allowed,
              const std::vector<std::string>& required,
              std::map<std::string, std::string>& out);

struct Board {
    int width = 0;
    int height = 0;
    Pos start{0, 0};
    Pos exit_pos{0, 0};
    Pos player{0, 0};
    std::string status = "ONGOING";
    int moves = 0;
    int pushes = 0;
    int undos = 0;
    int shifts = 0;
    Board() = default;
    Board(int w, int h, Pos s, Pos e);
    Board clone() const;
};

bool in_bounds(const Board& board, int row, int col);
bool direction_delta(const std::string& text, Pos& delta);
void snap_to_exit(Board& board);
int metric_distance(const Board& board);
std::string validate_coord(const Board& board, int row, int col);

struct RegistrySnapshot {
    int next_id = 1;
    std::vector<std::pair<int, Pos>> rows;
};

class Registry {
public:
    Registry() = default;
    int add(int row, int col);
    int at(int row, int col) const;
    Pos position(int block_id) const;
    int count() const;
    std::vector<int> all_ids() const;
    void move_chain(const std::vector<int>& ids, int dr, int dc);
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot& snap);
private:
    std::unordered_map<int, Pos> blocks_;
    std::unordered_map<std::string, int> cells_;
    int next_id_ = 1;
};

struct JournalEntry {
    std::string kind;
    int score = 0;
    Board board;
    RegistrySnapshot registry;
};

class Journal {
public:
    void clear();
    void record(const std::string& kind, int score, const Board& board,
                const Registry& registry);
    int size() const;
    int total_points() const;
    std::vector<int> point_values() const;
    bool rewind(int count, JournalEntry& oldest, int& actual);
private:
    std::deque<JournalEntry> entries_;
};

struct PlaceResult { std::string error; int block_id = 0; };
struct MoveResult { std::string error; int row = 0; int col = 0; int shifted = 0; };
struct UndoResult { std::string error; int actual = 0; };

class OperationEngine {
public:
    std::string initialize(int width, int height, Pos start, Pos exit_pos);
    PlaceResult place(int row, int col);
    MoveResult move(const std::string& direction);
    UndoResult undo(int count);
    bool ready() const { return ready_; }
    Board& board() { return board_; }
    const Board& board() const { return board_; }
    Registry& registry() { return registry_; }
    const Registry& registry() const { return registry_; }
    Journal& journal() { return journal_; }
    const Journal& journal() const { return journal_; }
private:
    bool ready_ = false;
    Board board_;
    Registry registry_;
    Journal journal_;
};

struct BlockView { int id = 0; int row = 0; int col = 0; int distance = 0; };
std::vector<BlockView> filter_blocks(const Registry& registry,
                                     const std::function<bool(int, int)>& predicate);
std::string cell_kind(const Board& board, const Registry& registry, int row, int col);
std::vector<BlockView> sorted_blocks(const Registry& registry);
std::vector<BlockView> near_blocks(const Registry& registry, int row, int col,
                                   int radius, int limit);
std::vector<BlockView> top_blocks(const Registry& registry, const std::string& key,
                                  int limit);

struct Stats { int mean = 0; int median = 0; int p90 = 0; int max = 0; int outliers = 0; };
Stats statistics(const std::vector<int>& values);
int puzzle_score(const Board& board, const Journal& journal);
std::string grade_for(int score);
std::vector<std::string> render_report(const Board& board, const Journal& journal,
                                       int block_count);
std::string render_state_header(const Board& board, int block_count);
}
