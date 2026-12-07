#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <string>
#include <vector>

namespace app {

const long long MAXINT = 1099511627776LL;
const int BORDER_MAX = 64;
const int TONE_MAX = 255;
const int Z_MAX = 999;
const int MAX_DEPTH = 512;

struct Tile {
    std::string tid;
    int x;
    int y;
    int w;
    int h;
    int z;
    int border;
    int tone;
};

struct Store {
    int cw;
    int ch;
    std::vector<Tile> tiles;
    std::vector<std::string> order;
};

struct Snapshot {
    bool has;
    Tile tile;
};

struct Entry {
    std::string kind;
    Snapshot before;
    Snapshot after;
};

struct History {
    std::vector<Entry> undo_stack;
    std::vector<Entry> redo_stack;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool parse_args(const std::vector<std::string> &tokens, int lo, int hi,
                std::vector<long long> &out);
bool in_range(long long value, long long lo, long long hi);
bool parse_id(const std::string &tok);
std::string validate_box(long long x, long long y, long long w, long long h,
                         int cw, int ch);
int tile_area(const Tile &tile);
int tile_outer_area(const Tile &tile);

void store_init(Store &st);
int store_count(const Store &st);
bool store_has(const Store &st, const std::string &tid);
Tile *store_get(Store &st, const std::string &tid);
const Tile *store_find(const Store &st, const std::string &tid);
void store_add(Store &st, const Tile &tile);
void store_drop(Store &st, const std::string &tid);
void store_put(Store &st, const Tile &tile);
std::vector<Tile> store_all(const Store &st);
std::vector<Tile> store_sorted_list(const Store &st);

std::string do_canvas(Store &st, long long w, long long h);
std::string do_create(Store &st, const std::string &tid, long long x, long long y,
                      long long w, long long h, long long z, long long border,
                      long long tone);
std::string do_move(Store &st, const std::string &tid, long long x, long long y);
std::string do_resize(Store &st, const std::string &tid, long long w, long long h,
                      long long border);
std::string do_delete(Store &st, const std::string &tid);
Snapshot take_snapshot(const Store &st, const std::string &tid);

void history_init(History &hist);
bool history_record(History &hist, const std::string &kind, const Snapshot &before,
                    const Snapshot &after);
bool history_take_undo(History &hist, Entry &out);
bool history_take_redo(History &hist, Entry &out);
void history_apply(Store &st, const Entry &entry);

std::vector<std::string> query_list(const Store &st);
std::string query_point(const Store &st, long long px, long long py);
bool query_contains(const Tile &tile, long long px, long long py);
std::vector<Tile> query_rect(const Store &st, long long x0, long long y0,
                             long long x1, long long y1);
std::vector<Tile> query_prefix(const Store &st, const std::string &prefix);

long long rank_score(const Tile &tile);
std::vector<Tile> rank_all(const Store &st);
std::vector<Tile> rank_top(const Store &st, long long k);
std::vector<std::string> rank_render(const Store &st, long long k);
bool rank_best_tone(const Store &st, Tile &out);

std::vector<long long> analytics_areas(const Store &st);
long long analytics_median(const std::vector<long long> &areas);
long long analytics_coverage(long long total, int cw, int ch);
std::string analytics_stats(const Store &st);
std::vector<std::string> analytics_histogram(const Store &st, long long bucket);
long long analytics_outer_total(const Store &st);

std::vector<std::string> dispatch(Store &st, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> run_stream_text(const std::string &text);

}

#endif
