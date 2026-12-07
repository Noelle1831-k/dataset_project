#ifndef JIGSAW_ENGINE_COMMON_HPP
#define JIGSAW_ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Range, Duplicate, Syntax, Unknown };

struct ProtocolError {
    Status code;
};

[[noreturn]] void fail(Status status);
std::string status_code(Status status);

struct Command {
    std::string verb;
    std::vector<std::string> args;
};

Command tokenize(const std::string& line);
std::string decode_id(const std::string& raw);
i64 decode_uint(const std::string& raw, i64 low = 0, i64 high = 1000000000LL);
std::vector<std::pair<std::string, std::string>> decode_key_values(
    const std::vector<std::string>& tokens,
    const std::unordered_set<std::string>& allowed);

struct Filters {
    std::optional<i64> difficulty;
    std::optional<bool> completed;
    std::optional<i64> min_pieces;
    std::optional<i64> max_pieces;
};

Filters decode_filters(const std::vector<std::string>& tokens);

struct Board {
    std::string board_id;
    i64 difficulty;
    i64 pieces;
    i64 placed = 0;
    i64 moves = 0;
    i64 elapsed = 0;
    i64 hints = 0;

    Board(std::string id, i64 diff, i64 count);
    bool complete() const;
    i64 score() const;
    i64 progress_bp() const;
};

Board make_board(const std::string& board_id, i64 difficulty, i64 pieces);

using Snapshot = std::map<std::string, Board>;

class Registry {
public:
    bool add(const Board& board);
    Board* get(const std::string& board_id);
    bool remove(const std::string& board_id);
    std::vector<const Board*> all_boards() const;
    std::size_t count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
private:
    std::unordered_map<std::string, Board> items_;
};

class JournalLog {
public:
    void capture(const Registry& registry);
    std::size_t depth() const;
    i64 rollback(Registry& registry, i64 steps);
    void clear();
private:
    std::deque<Snapshot> snapshots_;
};

struct UpdateField {
    std::string key;
    i64 value;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> register_board(const std::string& board_id,
                                            i64 difficulty, i64 pieces);
    std::vector<std::string> update(const std::string& board_id,
                                    const std::vector<UpdateField>& fields);
    std::vector<std::string> remove(const std::string& board_id);
    std::vector<std::string> rollback(i64 steps);
private:
    Registry& registry_;
    JournalLog& journal_;
};

bool matches(const Board& board, const Filters& criteria);
std::vector<const Board*> filter_boards(const Registry& registry, const Filters& criteria);
std::vector<const Board*> leaderboard(const Registry& registry, i64 limit);

std::string render_board(const Board& board);
i64 median(std::vector<i64> values);
std::vector<std::string> render_filter(const std::vector<const Board*>& boards);
std::vector<std::string> render_leaderboard(const std::vector<const Board*>& boards);

}  // namespace engine

#endif
