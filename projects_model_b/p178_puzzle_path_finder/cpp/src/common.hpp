#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    BadType,
    Missing,
    Range,
    BadCell,
    BadId,
    DupId,
    NotFound,
    Occupied,
    Full,
    NoLevel,
    StateErr,
    Empty,
    UnknownCmd
};

enum class Run { Running = 0, Complete, Stuck };

const int MIN_SIZE = 2;
const int MAX_SIZE = 16;
const int MAX_ARROWS = 64;
const int JOURNAL_DEPTH = 64;

extern const int DX[4];
extern const int DY[4];

struct Arrow {
    std::string ident;
    int x = 0;
    int y = 0;
    int dir = 0;
};

struct Snapshot {
    bool active = false;
    int size = 0;
    int sx = 0, sy = 0, gx = 0, gy = 0, px = 0, py = 0;
    i64 ticks = 0;
    int steps = 0;
    Run phase = Run::Running;
    std::vector<Arrow> arrows;
    std::vector<std::pair<int, int>> walls;
};

struct Registry {
    bool active = false;
    int size = 0;
    int sx = 0, sy = 0, gx = 0, gy = 0, px = 0, py = 0;
    i64 ticks = 0;
    int steps = 0;
    Run phase = Run::Running;
    std::map<std::string, Arrow> arrows;
    std::map<int, bool> walls;

    void reset(int n, int ax, int ay, int bx, int by);
    bool in_bounds(int x, int y) const;
    Arrow *arrow_at(int x, int y);
    const Arrow *arrow_at(int x, int y) const;
    bool add_arrow(const Arrow &arrow);
    bool remove_arrow(const std::string &ident);
    int arrow_count() const;
    int wall_count() const;
    bool has_wall(int x, int y) const;
    bool toggle_wall(int x, int y);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct Journal {
    std::deque<Snapshot> entries;

    void clear();
    void push(const Snapshot &snap);
    bool pop(Snapshot &out);
    int depth() const;
    int replay(int steps, Snapshot &out);
};

struct Outcome {
    Status status = Status::Ok;
    std::string line;
};

struct Report {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct Metrics {
    int count = 0;
    i64 mean = 0;
    int median = 0;
    int p90 = 0;
    int outliers = 0;
    int hist[4] = {0, 0, 0, 0};
};

using Pairs = std::vector<std::pair<std::string, std::string>>;
using Tokens = std::vector<std::string>;

std::string status_code(Status st);
std::string run_name(Run phase);

Tokens tokenize(const std::string &line);
bool is_comment(const Tokens &tokens);
bool split_pairs(const Tokens &tokens, std::string &command, Pairs &pairs);
bool decode_int(const std::string &raw, i64 &out);
bool decode_ident(const std::string &raw, std::string &out);
bool decode_cell(const std::string &raw, int &x, int &y);
const std::string *lookup(const Pairs &pairs, const std::string &key);
bool reject_unknown(const Pairs &pairs, const std::vector<std::string> &allowed);

int dir_index(const std::string &raw);
std::string dir_name(int index);
int rotate_index(int index, int steps);
bool valid_cell(int size, int x, int y);
int manhattan(int ax, int ay, int bx, int by);

Outcome op_init(Registry &reg, const Pairs &pairs);
Outcome op_wall(Registry &reg, const Pairs &pairs);
Outcome op_place(Registry &reg, const Pairs &pairs);
Outcome op_remove(Registry &reg, const Pairs &pairs);
Outcome op_rotate(Registry &reg, const Pairs &pairs);
Outcome op_step(Registry &reg, const Pairs &pairs);
Outcome op_undo(Registry &reg, Journal &journal, const Pairs &pairs);

Report op_query(const Registry &reg, const Pairs &pairs);
Report op_rank(const Registry &reg, const Pairs &pairs);

Metrics compute_metrics(const Registry &reg);
std::string stats_line(const Registry &reg);
std::string grade_for(i64 score);
std::string eval_line(const Registry &reg);
std::string state_line(const Registry &reg);

}  // namespace engine
