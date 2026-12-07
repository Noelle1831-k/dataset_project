#ifndef LAYOUT_APP_HPP
#define LAYOUT_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace layout {

const int MAX_SHAPES = 512;
const int COORD_MAX = 100000;
const int SIZE_LIMIT = 100000;
const int GRID_MAX = 4096;
const int LAYER_MAX = 9;
const int LAYER_SLOTS = 10;
const int UNDO_MAX = 64;
const int MAX_TOKEN_LEN = 9;
const int ID_MAX_LEN = 16;

const int OK_STATUS = 0;
const int SYNTAX_STATUS = 1;
const int RANGE_STATUS = 2;

struct Shape {
    std::string id;
    int x;
    int y;
    int w;
    int h;
    int layer;
};

struct Snapshot {
    std::string name;
    int grid;
    std::vector<Shape> shapes;
};

struct State {
    int grid;
    std::vector<Shape> shapes;
    std::vector<Snapshot> undo;
};

State new_state();
int find_index(const std::vector<Shape> &shapes, const std::string &target);
long long area_of(const Shape &item);
bool bbox_contains(const Shape &item, int x, int y, int w, int h);
bool boxes_overlap(const Shape &first, const Shape &second);

void tokenize(const std::string &line, std::vector<std::string> &tokens);
std::string command_name(const std::vector<std::string> &tokens);
int parse_int(const std::string &tok, int lo, int hi, int &value);
bool valid_id(const std::string &tok);
std::string int_error(int status);

void history_push(State &state, const std::string &name);
std::string history_undo(State &state);
int history_depth(const State &state);

void apply_grid(State &state, const std::vector<std::string> &tokens,
                std::vector<std::string> &out);
void apply_define(State &state, const std::vector<std::string> &tokens,
                   std::vector<std::string> &out);
void apply_move(State &state, const std::vector<std::string> &tokens,
                std::vector<std::string> &out);
void apply_resize(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out);
void apply_align(State &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out);

std::vector<std::string> select_ids(const std::vector<Shape> &shapes, int x, int y,
                                    int w, int h);
std::string format_select(const std::vector<std::string> &ids);
void apply_select(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out);
void apply_export(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out);

bool rank_less(const Shape &a, const Shape &b);
std::vector<Shape> rank_top(const std::vector<Shape> &shapes, int k);
std::string format_top(const std::vector<Shape> &entries);
void apply_top(State &state, const std::vector<std::string> &tokens,
               std::vector<std::string> &out);

long long total_area(const std::vector<Shape> &shapes);
std::string extremum(const std::vector<Shape> &shapes, bool want_max);
int overlap_count(const std::vector<Shape> &shapes);
std::string layer_histogram(const std::vector<Shape> &shapes);
std::string stats_line(const std::vector<Shape> &shapes);
void apply_stats(State &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out);

}  // namespace layout

#endif
