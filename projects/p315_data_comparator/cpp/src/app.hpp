#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

const int MAX_COLS = 12;
const int MAX_ROWS = 200;
const int MAX_SETS = 20;
const int MAX_HISTORY = 150;
const int MAX_UNDO = 100;
const long long VALUE_MIN = -1000000;
const long long VALUE_MAX = 1000000;
const long long MAX_ROW_ID = 1000000;

struct Dataset {
    string name;
    int cols;
    map<long long, vector<long long> > rows;
    Dataset() : cols(0) {}
};

struct Store {
    map<string, Dataset> sets;
    long long seq;
    Store() : seq(0) {}
};

struct History {
    vector<Store> stack;
    void push(Store &store);
    long long depth() const;
    long long undo(Store &store, long long count);
    void clear();
};

struct DiffRow {
    long long row;
    long long d;
    long long a;
    long long b;
    vector<long long> v;
};

struct ColStat {
    int col;
    long long diffs;
    long long delta;
    long long maxd;
};

struct Stats {
    long long rows;
    long long cols;
    long long cells;
    long long sum;
    long long mean;
    long long minv;
    long long maxv;
    long long distinct;
    Stats() : rows(0), cols(0), cells(0), sum(0), mean(0),
              minv(0), maxv(0), distinct(0) {}
};

struct Outcome {
    bool ok;
    string err;
    string name;
    long long row;
    long long val;
    int col;
    int cols;
    long long n;
    long long depth;
    long long common;
    long long miss_a;
    long long miss_b;
    long long diffs;
    long long delta;
    long long k;
    Stats stats;
    vector<DiffRow> rows_out;
    vector<ColStat> cols_out;
    Outcome() : ok(true), row(0), val(0), col(0), cols(0), n(0),
                depth(0), common(0), miss_a(0), miss_b(0), diffs(0),
                delta(0), k(0) {}
};

Outcome ok_outcome();
Outcome err_outcome(const string &code);

vector<string> tokenize(const string &line);
bool is_name(const string &tok);
bool parse_int(const string &tok, long long &out);
bool parse_value(const string &tok, long long &out);
bool parse_row_id(const string &tok, long long &out);
bool parse_count(const string &tok, long long &out);

Store new_store();
bool get_set(Store &store, const string &name, Dataset **out);
bool has_set(Store &store, const string &name);
Dataset &create_set(Store &store, const string &name, int cols);
bool get_row(Dataset &ds, long long row_id, vector<long long> **out);
void add_row(Dataset &ds, long long row_id, const vector<long long> &vals);
void set_cell(Dataset &ds, long long row_id, int col, long long val);
bool del_row(Dataset &ds, long long row_id);

long long abs_int(long long x);
long long trunc_div(long long num, long long den);
void row_overlap(Dataset &a, Dataset &b, vector<long long> &common,
                 long long &miss_a, long long &miss_b);
void col_delta(Dataset &a, Dataset &b, int col,
               const vector<long long> &ids, long long &diffs,
               long long &delta, long long &peak);
Stats stats_of(Dataset &ds);

Outcome cmd_create(Store &store, History &hist, const vector<string> &args);
Outcome cmd_add(Store &store, History &hist, const vector<string> &args);
Outcome cmd_set(Store &store, History &hist, const vector<string> &args);
Outcome cmd_del(Store &store, History &hist, const vector<string> &args);
Outcome cmd_undo(Store &store, History &hist, const vector<string> &args);

Outcome cmd_compare(Store &store, const vector<string> &args);
Outcome cmd_diffs(Store &store, const vector<string> &args);
Outcome cmd_dump(Store &store, const vector<string> &args);

Outcome cmd_rank(Store &store, const vector<string> &args);
Outcome cmd_stats(Store &store, const vector<string> &args);

#endif
