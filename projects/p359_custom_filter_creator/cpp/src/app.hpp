#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

constexpr int MAX_IMAGES = 64;
constexpr int MAX_FILTERS = 64;
constexpr int MAX_PIXELS = 1024;
constexpr long long LCG_MOD = 2147483647LL;
constexpr long long LCG_MUL = 48271LL;
constexpr long long SEED_MAX = 1000000LL;
constexpr long long CHECKSUM_MOD = 1000000007LL;

struct Image {
    std::string id;
    int w;
    int h;
    std::vector<int> grid;
};

struct Filter {
    std::string id;
    int brightness;
    int contrast;
    int saturation;
    int blur;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    std::vector<int> grid;
};

struct State {
    std::vector<Image> images;
    std::vector<Filter> filters;
    std::vector<HistoryEntry> history;
    long long applies;
    long long undos;
};

struct Metrics {
    long long checksum;
    int mean;
    int min_value;
    int max_value;
    int median;
};

struct RankRow {
    std::string id;
    long long value;
};

// parser.cpp
std::vector<std::string> split_tokens(const std::string &line);
bool valid_id(const std::string &text);
bool parse_int(const std::string &text, long long &out);
bool in_range(long long value, long long low, long long high);
bool is_quit(const std::vector<std::string> &tokens);

// store.cpp
void init_state(State &state);
Image *find_image(State &state, const std::string &image_id);
Filter *find_filter(State &state, const std::string &filter_id);
void add_image(State &state, const std::string &image_id, int width, int height,
               const std::vector<int> &grid);
void add_filter(State &state, const std::string &filter_id, int brightness,
                int contrast, int saturation, int blur);
void remove_image(State &state, const std::string &image_id);
void remove_filter(State &state, const std::string &filter_id);
std::vector<int> gen_grid(int width, int height, long long seed);

// analytics.cpp
int clamp_pixel(long long value);
long long trunc_div(long long value, long long denom);
long long grid_checksum(const std::vector<int> &grid);
long long grid_sum(const std::vector<int> &grid);
Metrics grid_metrics(const std::vector<int> &grid);
long long sum_of_means(const State &state);

// history.cpp
void record_image(State &state, const std::string &image_id);
void record_filter(State &state, const std::string &filter_id);
void record_apply(State &state, const std::string &image_id,
                  const std::vector<int> &old_grid);
bool undo_last(State &state, HistoryEntry &entry);

// mutations.cpp
std::vector<int> transform_grid(const std::vector<int> &grid, int width,
                                int height, const Filter &preset);
std::string handle_image(State &state, const std::vector<std::string> &tokens);
std::string handle_filter(State &state, const std::vector<std::string> &tokens);
std::string handle_apply(State &state, const std::vector<std::string> &tokens);

// query.cpp
std::string handle_query(State &state, const std::vector<std::string> &tokens);
std::string handle_hist(State &state, const std::vector<std::string> &tokens);
std::string handle_preview(State &state, const std::vector<std::string> &tokens);

// ranking.cpp
long long metric_value(const Image &image, const std::string &metric);
std::string handle_rank(State &state, const std::vector<std::string> &tokens);

// main.cpp
std::string stats_report(const State &state);
std::string dispatch(State &state, const std::vector<std::string> &tokens);

#endif
