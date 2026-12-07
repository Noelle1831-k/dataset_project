#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

const int kHashMod = 1000003;
const int kHashSub = 1000033;
const int kUndoCap = 64;
const int kMaxRank = 16;
const int kMaxDim = 64;

struct Canvas {
    int width;
    int height;
    vector<int> grid;

    Canvas();
    Canvas(int w, int h, int base);
    int index(int x, int y) const;
    int get(int x, int y) const;
    void put(int x, int y, int value);
    int pixel_count() const;
};

struct Frame {
    int width;
    int height;
    vector<int> grid;
};

struct HistoryState {
    vector<Frame> frames;
    void push(const Canvas &canvas);
    void clear();
    int depth() const;
    int undo(Canvas &canvas, int steps);
};

struct Region {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct RankPair {
    int value;
    int count;
};

bool is_blank(const string &line);
vector<string> tokenize(const string &line);
bool to_int(const string &tok, int &out);
bool int_arg(const vector<string> &args, size_t pos, int &out);
bool in_range(int value, int low, int high);
bool valid_value(int value);
bool valid_coord(int value, int limit);
bool valid_dim(int value);
string upper_copy(const string &text);

int mix_hash(int seed, int x, int y, int cell);
int clamp_value(int value);

bool resolve_region(const Canvas *canvas, const vector<string> &args,
                    Region &region, string &err);
vector<int> scan_region(const Canvas &canvas, const Region &region);
bool range_stat(const Canvas &canvas, const Region &region,
                int &out_min, int &out_max, int &out_sum, int &out_count);
void seam_metrics(const Canvas &canvas, int &out_h, int &out_v);

bool do_new(const vector<string> &args, HistoryState &history, Canvas &canvas,
            string &reply);
string do_set(Canvas *canvas, HistoryState &history, const vector<string> &args);
string do_rect(Canvas *canvas, HistoryState &history, const vector<string> &args);
string do_noise(Canvas *canvas, HistoryState &history, const vector<string> &args);
string do_blend(Canvas *canvas, HistoryState &history, const vector<string> &args);
int blend_target(const string &mode, int current, int value);

vector<int> color_counts(const Canvas &canvas);
bool comes_before(const RankPair &left, const RankPair &right);
vector<RankPair> top_pairs(const Canvas &canvas, int limit);
string rank_report(const Canvas &canvas, int limit);

int integer_mean(int total, int count);
int palette_spread(const Canvas &canvas);
string stats_report(const Canvas *canvas);
string region_report(const Canvas &canvas, const Region &region);

#endif
