#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <istream>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

struct Shape {
    ll id;
    ll layer;
    ll x;
    ll y;
    ll w;
    ll h;
    ll color;
    ll opacity;
};

struct HistoryEntry {
    std::string kind;
    ll id;
    std::size_t index;
    Shape before;
};

struct State {
    std::vector<Shape> shapes;
    std::vector<HistoryEntry> history;
};

bool parse_integer(const std::string &text, ll &out);
std::vector<std::string> tokenize(const std::string &line);
std::string uppercase(const std::string &text);
bool integer_args(const std::vector<std::string> &args, std::vector<ll> &out);
bool require_count(const std::vector<std::string> &args, std::size_t expected);
bool within(ll value, ll low, ll high);

void init_state(State &state);
Shape make_shape(ll id, ll layer, ll x, ll y, ll w, ll h, ll color, ll opacity);
ll shape_area(const Shape &shape);
int find_index(const std::vector<Shape> &shapes, ll id);
Shape *get_shape(std::vector<Shape> &shapes, ll id);
void insert_at(std::vector<Shape> &shapes, std::size_t index, const Shape &shape);
void remove_at(std::vector<Shape> &shapes, std::size_t index);

void record_add(State &state, ll id);
void record_update(State &state, const Shape &before);
void record_delete(State &state, std::size_t index, const Shape &before);
std::string undo_state(State &state);

std::string add_shape(State &state, const std::vector<std::string> &args);
std::string update_shape(State &state, const std::vector<std::string> &args);
std::string delete_shape(State &state, const std::vector<std::string> &args);

std::vector<Shape> collect_layer(const std::vector<Shape> &shapes, ll layer);
std::string format_shape(const Shape &shape);
std::vector<std::string> list_command(State &state, const std::vector<std::string> &args);

std::vector<Shape> ranked_shapes(const std::vector<Shape> &shapes, ll count);
std::vector<std::string> top_command(State &state, const std::vector<std::string> &args);

std::vector<ll> compute_stats(const std::vector<Shape> &shapes);
std::string stats_command(State &state, const std::vector<std::string> &args);

std::vector<std::string> execute_line(State &state, const std::string &line);
void run(std::istream &input);

#endif
