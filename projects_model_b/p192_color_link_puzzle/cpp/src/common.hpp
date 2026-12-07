#ifndef COLOR_LINK_COMMON_HPP
#define COLOR_LINK_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError {
    std::string code;
};

struct Pair {
    std::string key;
    std::string value;
};

struct Parsed {
    std::string command;
    std::vector<Pair> pairs;
};

struct Board {
    int rows = 0;
    int cols = 0;
    int level = 1;
    int colors = 3;
    int prev_color = 0;
    i64 moves = 0;
    i64 score = 0;
    i64 combo = 0;
    i64 cleared = 0;
    i64 target = 0;
    std::vector<std::vector<int>> grid;
};

struct Link {
    int seq = 0;
    std::string id;
    int color = 0;
    int size = 0;
    i64 score = 0;
    int combo = 0;
};

struct LinkEvent {
    std::string id;
    int color = 0;
    int size = 0;
    int combo = 1;
    i64 gain = 0;
    i64 score = 0;
    i64 moves = 0;
    bool crossed = false;
    i64 target = 0;
};

struct UndoEvent {
    int count = 0;
    int depth = 0;
    i64 score = 0;
    i64 moves = 0;
};

struct Stats {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 spread = 0;
    int outliers = 0;
    std::string best_id = "NONE";
    i64 best_score = 0;
};

Parsed lex_parse(const std::string &line);
bool lex_has(const Parsed &parsed, const std::string &key);
void lex_ensure(const Parsed &parsed, std::initializer_list<const char *> allowed);
i64 lex_get(const Parsed &parsed, const std::string &key, i64 fallback);
i64 lex_required(const Parsed &parsed, const std::string &key);
i64 lex_range(i64 value, i64 low, i64 high);
void lex_no_args(const Parsed &parsed);

Board dom_board(int rows, int cols, int level, int colors);
Board dom_clone(const Board &board);
bool dom_in_bounds(const Board &board, int row, int col);
int dom_color_at(const Board &board, int row, int col);
int dom_clear_component(Board &board, int row, int col);
int dom_empty_count(const Board &board);
Link dom_link(int seq, int color, int size, i64 score, int combo);

class Registry {
public:
    Registry() = default;
    void reset();
    Link add(int color, int size, i64 score, int combo);
    const Link *get(const std::string &id) const;
    void remove_last(const std::string &id);
    std::vector<Link> all_links() const;
    int count() const;
    int total_size() const;
    i64 total_score() const;

private:
    std::unordered_map<std::string, Link> chains_;
    int next_seq_ = 1;
};

class Journal {
public:
    void clear();
    int depth() const;
    bool has_history() const;
    std::string latest_chain_id() const;
    void record(const Board &board, const std::string &chain_id);
    Board replay(Registry &registry);

private:
    struct Entry {
        Board board;
        std::string chain_id;
    };
    std::vector<Entry> records_;
};

class OperationEngine {
public:
    Board &start(int rows, int cols, int level, int colors);
    Board &require_board();
    const Board &require_board() const;
    LinkEvent link(int r1, int c1, int r2, int c2);
    UndoEvent undo(int count);
    Registry &registry();
    const Registry &registry() const;

private:
    std::unique_ptr<Board> board_;
    Registry registry_;
    Journal journal_;
};

std::vector<Link> search_filter(const std::vector<Link> &links, int color, int min_size);
std::vector<Link> search_select(const std::vector<Link> &links, const std::string &mode, int limit);
bool search_valid_sort(const std::string &mode);

Stats met_compute(const std::vector<Link> &links);
std::vector<std::string> met_render_eval(const Board &board, const Registry &registry, const Stats &stats);
std::vector<std::string> met_render_state(const Board &board, const Registry &registry);

}  // namespace engine

#endif
