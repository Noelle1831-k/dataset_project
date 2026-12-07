#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::deque;
using std::pair;
using std::string;
using std::unordered_map;
using std::vector;

namespace limits {
const int canvas_min = 1;
const int canvas_max = 8192;
const int coord_min = 0;
const int coord_max = 8191;
const int frame_min = 1;
const int frame_max = 8192;
const int border_max = 64;
const int zorder_min = 0;
const int zorder_max = 99;
const int journal_cap = 64;
const int rank_max = 50;
}  // namespace limits

enum class Status { Ok = 0, BadArg, NotFound, Empty };
enum class LexCode { Ok = 0, Args, Range };

struct Range {
    i64 low;
    i64 high;
};

struct Frame {
    string photo;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int border = 0;
    int zorder = 0;

    i64 area() const { return static_cast<i64>(w) * h; }
    i64 ring_px() const { return static_cast<i64>(border) * 2 * (w + h); }
    pair<int, int> center() const { return pair<int, int>(x + w / 2, y + h / 2); }
    Frame clone() const { return Frame{photo, x, y, w, h, border, zorder}; }
};

struct Layout {
    string ident;
    int width = 0;
    int height = 0;
    unordered_map<string, Frame> frames;

    i64 area() const { return static_cast<i64>(width) * height; }
};

struct Outcome {
    bool ok = true;
    bool stop = false;
    vector<string> lines;
};

struct Token {
    string verb;
    vector<string> args;
};

// lexer.cpp
Token split_line(const string &raw);
LexCode decode_int(const string &token, i64 &out);
LexCode decode_id(const string &token, string &out);
LexCode decode_uint(const string &token, i64 low, i64 high, i64 &out);
LexCode decode_operands(const vector<string> &args, size_t id_count, vector<string> &ids,
                        vector<i64> &nums, const vector<Range> &ranges);
string lex_name(LexCode code);
vector<string> read_lines(std::istream &in);

// domain.cpp
Frame build_frame(const string &photo, int x, int y, int w, int h, int border, int zorder);
Layout build_layout(const string &ident, int width, int height);
bool frame_fits(const Layout &layout, int x, int y, int w, int h);
bool zorder_free(const Layout &layout, int zorder, const string &skip);
int first_free_zorder(const Layout &layout);
unordered_map<string, Frame> snapshot_frames(const Layout &layout);

// registry.cpp
class Registry {
public:
    Layout *create(const string &ident, int width, int height);
    Layout *get(const string &ident);
    Frame *find_frame(Layout &layout, const string &photo);
    bool has_frame(const Layout &layout, const string &photo) const;
    void put(Layout &layout, const Frame &frame);
    bool drop(Layout &layout, const string &photo);
    int frame_count(const Layout &layout) const;
    int layout_count() const;
    int total_frames() const;
    int touch();
    int mutations() const { return mutations_; }
    int created() const { return created_; }

private:
    unordered_map<string, Layout> layouts_;
    int mutations_ = 0;
    int created_ = 0;
};

// journal.cpp
struct Snapshot {
    string kind;
    unordered_map<string, Frame> frames;
};

class Journal {
public:
    explicit Journal(int cap = limits::journal_cap);
    int record(const string &layout_id, const string &kind,
               const unordered_map<string, Frame> &frames);
    bool undo(const string &layout_id, Snapshot &out);
    int depth(const string &layout_id) const;
    void forget(const string &layout_id);

private:
    unordered_map<string, deque<Snapshot>> stacks_;
    int cap_;
};

// search.cpp
bool rank_less(const Frame &left, const Frame &right);
vector<Frame> rank_frames(const vector<Frame> &frames, int limit);
int count_bordered(const vector<Frame> &frames);
Frame *largest_frame(vector<Frame> &frames);

// metrics.cpp
struct Metrics {
    int frames = 0;
    i64 total = 0;
    i64 used = 0;
    i64 canvas = 0;
    i64 coverage = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 border_px = 0;
    int small = 0;
    int large = 0;
};

vector<Frame> collect_frames(const Layout &layout);
Metrics evaluate_metrics(const Layout &layout);
string format_frame(const string &layout_id, const Frame &frame);
string format_fit(const Layout &layout);
string format_rank(int index, const Frame &frame);
string format_report(const Layout &layout, int bordered, const Frame *hero);

// ops.cpp
Outcome fail(const string &code);
Outcome succeed(const vector<string> &lines);

class Engine {
public:
    Outcome handle(const string &verb, const vector<string> &args);
    Registry &registry() { return reg_; }
    Journal &journal() { return log_; }

private:
    Outcome cmd_layout(const vector<string> &args);
    Outcome cmd_place(const vector<string> &args);
    Outcome cmd_move(const vector<string> &args);
    Outcome cmd_style(const vector<string> &args);
    Outcome cmd_remove(const vector<string> &args);
    Outcome cmd_rollback(const vector<string> &args);
    Outcome cmd_inspect(const vector<string> &args);
    Outcome cmd_fit(const vector<string> &args);
    Outcome cmd_report(const vector<string> &args);

    Layout *require_layout(const string &ident, Outcome &bad);
    Frame *require_frame(Layout &layout, const string &photo, Outcome &bad);
    void snapshot(Layout &layout, const string &kind);

    Registry reg_;
    Journal log_;
};

// main.cpp
int run(std::istream &in, std::ostream &out);

}  // namespace engine
