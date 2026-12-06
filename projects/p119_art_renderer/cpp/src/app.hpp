#ifndef ART_RENDERER_APP_HPP
#define ART_RENDERER_APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <string>
#include <vector>

const int MAX_LAYERS = 64;
const int MAX_DIM = 64;
const int MAX_PIXELS = 4096;
const int MAX_HISTORY = 256;
const long long SEED_MOD = 2147483647LL;
const long long SEED_MUL = 48271LL;
const int INK_LEVEL = 127;

struct Layer {
    std::string lid;
    int w;
    int h;
    int base;
    int texture;
    int stroke;
    int edits;
    std::string palette;
    std::vector<int> pixels;
};

struct Snapshot {
    std::string kind;
    std::string lid;
    bool present;
    Layer layer;
};

struct Store {
    std::map<std::string, Layer> layers;
    std::vector<Snapshot> history;
};

struct Metrics {
    int count;
    int low;
    int high;
    int total;
    int ink;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool is_ascii_alnum(char ch);
bool is_valid_id(const std::string &tok);
bool parse_int(const std::string &tok, int &value);
bool parse_in_range(const std::string &tok, int low, int high, int &value, std::string &code);
std::string to_upper(const std::string &tok);
std::string match_enum(const std::string &tok, const std::vector<std::string> &allowed);
int trunc_div(int numerator, int denominator);
int clamp_int(int value, int low, int high);

/* store.cpp */
long long id_seed(const std::string &lid);
std::vector<int> seed_pixels(const std::string &lid, int total, int base, int texture);
Layer make_layer(const std::string &lid, int w, int h, int base, int texture, int stroke);
Layer clone_layer(const Layer &layer);
Layer *store_get(Store &store, const std::string &lid);
void store_insert(Store &store, const Layer &layer);
bool store_drop(Store &store, const std::string &lid);
int store_size(const Store &store);
void store_record(Store &store, const std::string &kind, const std::string &lid, const Layer *layer);
void store_restore(Store &store, const std::string &lid, const Snapshot &entry);
int store_history_size(const Store &store);

/* mutations.cpp */
int neighbor_avg(const std::vector<int> &pixels, int w, int h, int x, int y, int radius);
std::vector<int> filter_targets(const Layer &layer, const std::string &kind, int strength);
std::string handle_create(Store &store, const std::vector<std::string> &args);
std::string handle_set(Store &store, const std::vector<std::string> &args);
std::string handle_filter(Store &store, const std::vector<std::string> &args);
std::string handle_palette(Store &store, const std::vector<std::string> &args);
std::string handle_del(Store &store, const std::vector<std::string> &args);

/* history.cpp */
std::string undo(Store &store, int steps);
std::string handle_undo(Store &store, const std::vector<std::string> &args);

/* query.cpp */
Metrics scan_layer(const Layer &layer);
std::vector<int> sorted_values(const Layer &layer);
int ink_bps(const Metrics &metrics);
std::string layer_header(const Layer &layer);
bool compare_id(const std::string &a, const std::string &b);
std::vector<Layer> collect_layers(const Store &store, bool keep_all);

/* ranking.cpp */
int compute_score(const Layer &layer, const Metrics &metrics);
std::vector<std::string> rank(const Store &store, int limit);
std::vector<std::string> handle_rank(Store &store, const std::vector<std::string> &args);

/* analytics.cpp */
int median_of(const std::vector<int> &values);
int variance_of(const std::vector<int> &values, int mean);
std::vector<std::string> handle_stats(Store &store, const std::vector<std::string> &args);

/* main.cpp */
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> normalize_result(const std::string &text);
int run_stream();

#endif
