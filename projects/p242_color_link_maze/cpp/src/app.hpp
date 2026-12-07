#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_DIM = 20;
const int MAX_COLOR = 9;
const int MAX_PATH = 400;
const int MAX_ANCHORS = 64;

struct Coord {
    int r;
    int c;
};

struct Anchor {
    int color;
    int r;
    int c;
};

struct HistoryEntry {
    int kind;
    int color;
    std::vector<Coord> cells;
    std::vector<int> prev;
};

struct Store {
    int rows;
    int cols;
    bool inited;
    std::vector<int> cells;
    std::vector<Anchor> anchors;
    std::vector<std::vector<Coord> > links;
    std::vector<HistoryEntry> history;

    Store();
    void reset(int row_count, int col_count);
    int index(int r, int c) const;
    int get(int r, int c) const;
    void put(int r, int c, int color);
    int anchor_count(int color) const;
    bool add_anchor(int color, int r, int c);
    bool remove_anchor(int color, int r, int c);
    std::vector<Coord> anchors_of(int color) const;
    bool has_link(int color) const;
    void set_link(int color, const std::vector<Coord> &path);
    void clear_link(int color);
    int link_len(int color) const;
    int covered() const;
    std::vector<Coord> color_cells(int color) const;
    void push_history(const HistoryEntry &entry);
    bool pop_history(HistoryEntry &entry);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool parse_args(const std::vector<std::string> &tokens, int count,
                std::vector<long long> &out);
bool in_range(long long value, long long low, long long high);
bool dim_ok(long long value);
bool color_ok(long long value);
bool cell_ok(int rows, int cols, long long r, long long c);
bool parse_path(const std::vector<std::string> &tokens, int need,
                std::vector<Coord> &out);

bool same_cell(const Coord &a, const Coord &b);
bool duplicate_cell(const std::vector<Coord> &coords);
bool gap_cell(const std::vector<Coord> &coords);
std::vector<std::string> apply_node(Store &store, long long color,
                                    long long r, long long c);
std::vector<std::string> apply_link(Store &store, long long color,
                                    const std::vector<Coord> &coords);

void push_node(Store &store, int color, int r, int c);
void push_link(Store &store, int color, const std::vector<Coord> &cells,
               const std::vector<int> &prev);
int depth(const Store &store);
bool undo(Store &store, std::string &line);

std::vector<std::string> handle_query(Store &store,
                                      const std::vector<std::string> &tokens);

std::vector<int> rank_colors(const Store &store, int top_k);
std::string format_top(const Store &store, int top_k);

int pending_count(const Store &store);
int link_component(const Store &store);
int compute_score(const Store &store);

struct Stats {
    int links;
    int anchors;
    int covered;
    int total;
    int coverage_bp;
    int longest;
    int meanlen;
    int pending;
};

Stats compute_stats(const Store &store);
std::string format_stats(const Store &store);

std::vector<std::string> dispatch(Store &store,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> run_stream(const std::string &text);
int main(void);

#endif
