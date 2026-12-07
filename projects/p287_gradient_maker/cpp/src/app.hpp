#ifndef GRADIENT_APP_HPP
#define GRADIENT_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

const int MAX_GRADIENTS = 64;
const int MAX_STOPS = 8;
const int HISTORY_LIMIT = 128;
const int TOP_LIMIT = 64;
const int DARK_LIMIT = 128;

struct Stop {
    int pos;
    int r;
    int g;
    int b;
};

struct Gradient {
    std::string gid;
    std::string gtype;
    int angle;
    int opacity;
    std::vector<Stop> stops;
};

struct Store {
    std::vector<Gradient> items;
};

struct SnapshotList {
    std::vector<std::vector<Gradient> > states;
};

struct RankRow {
    int value;
    std::string gid;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &tok, int &value);
bool in_range(int value, int low, int high);
bool valid_id(const std::string &tok);
bool norm_hex(const std::string &tok, std::string &out);
bool pick_option(const std::string &tok, std::initializer_list<const char *> opts, std::string &out);

void rgb_of(const std::string &hx, int &r, int &g, int &b);
int lum_of(int r, int g, int b);
Gradient *find_gradient(Store &store, const std::string &gid);
const Gradient *find_gradient(const Store &store, const std::string &gid);
bool store_has(const Store &store, const std::string &gid);
Gradient *create_gradient(Store &store, const std::string &gid, const std::string &gtype, int angle, int opacity);
bool remove_gradient(Store &store, const std::string &gid);
std::vector<std::string> sorted_ids(const Store &store);
std::vector<Gradient> snapshot_store(const Store &store);
void restore_store(Store &store, const std::vector<Gradient> &snap);
int stop_index(const Gradient &g, int pos);
bool put_stop(Gradient &g, int pos, const std::string &hx);
int stop_count(const Gradient &g);
int span_width(const Gradient &g);
int mean_lum(const Gradient &g);
std::vector<Stop> sorted_stops(const Gradient &g);

std::vector<std::string> handle_def(Store &store, SnapshotList &hist, const std::vector<std::string> &args);
std::vector<std::string> handle_stop(Store &store, SnapshotList &hist, const std::vector<std::string> &args);
std::vector<std::string> handle_set(Store &store, SnapshotList &hist, const std::vector<std::string> &args);
std::vector<std::string> handle_del(Store &store, SnapshotList &hist, const std::vector<std::string> &args);

void push_history(SnapshotList &hist, const std::vector<Gradient> &snap);
int undo_history(Store &store, SnapshotList &hist, int k);
std::vector<std::string> handle_undo(Store &store, SnapshotList &hist, const std::vector<std::string> &args);

bool match_filter(const Gradient &g, const std::string &flt);
std::vector<std::string> candidate_ids(const Store &store, const std::string &flt);
int coverage_index(const std::vector<Stop> &stops, int pos);
int filtered_stop_total(const Store &store, const std::string &flt);

int metric_value(const Gradient &g, const std::string &metric);
std::vector<RankRow> rank_rows(const Store &store, const std::string &flt, const std::string &metric);
std::vector<std::string> handle_top(const Store &store, const std::vector<std::string> &args);

std::string hex_of(int r, int g, int b);
int lerp_channel(int a, int b, int num, int den);
std::vector<std::string> sample_lines(const Gradient &g, int n);
std::vector<std::string> handle_sample(const Store &store, const std::vector<std::string> &args);
std::vector<std::string> stats_lines(const Store &store);

std::vector<std::string> dispatch_command(Store &store, SnapshotList &hist, const std::vector<std::string> &toks);

#endif
