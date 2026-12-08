#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::map;
using std::string;
using std::unordered_map;
using std::vector;

enum class Status { Ok = 0, Syntax, BadArg, Bounds, Duplicate, NotFound, Empty, Rollback };

const char *status_code(Status st);

const int kGrid = 32;
const int kBins = 8;
const int kMaxTokens = 32;
const i64 kHashMod = 2147483647LL;

struct Texture {
    string tid;
    i64 seed = 0;
    i64 scale = 4;
    i64 octaves = 3;
    i64 contrast = 50;
    string blend = "NORMAL";
    string tiling = "CLAMP";

    string render_key() const;
    i64 value_of(const string &name) const;
};

struct Snapshot {
    unordered_map<string, Texture> items;
    vector<string> order;
};

class Registry {
public:
    unordered_map<string, Texture> items;
    vector<string> order;
    i64 define_count = 0;
    i64 update_count = 0;
    i64 remove_count = 0;

    i64 count() const;
    bool has(const string &tid) const;
    const Texture *get(const string &tid) const;
    void add(const Texture &tex);
    bool replace(const Texture &tex);
    bool remove(const string &tid);
    vector<string> ids() const;
    vector<Texture> values() const;
    i64 total_of(const string &field) const;
    Snapshot snapshot() const;
    i64 restore(const Snapshot &snap);
};

class JournalLog {
public:
    vector<string> labels_log;
    vector<Snapshot> entries;

    i64 depth() const;
    void push(const string &label, const Snapshot &snap);
    bool rollback(i64 steps, Snapshot &out);
    vector<string> recent(i64 limit) const;
    string summary() const;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    i64 define_calls = 0;
    i64 update_calls = 0;
    i64 remove_calls = 0;
    i64 rollback_calls = 0;

    Status define(const map<string, string> &fields);
    Status update(const map<string, string> &fields);
    Status remove(const map<string, string> &fields);
    Status rollback(const map<string, string> &fields);
};

struct Criteria {
    string blend;
    string tiling;
    bool has_blend = false;
    bool has_tiling = false;
    i64 min_contrast = 0;
    i64 max_contrast = 0;
    bool has_min = false;
    bool has_max = false;
    string sort = "id";
    string order = "asc";
    i64 limit = 0;
};

struct Metrics {
    i64 mean = 0;
    i64 median = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 spread = 0;
    i64 energy = 0;
    i64 coverage_bp = 0;
    i64 unique = 0;
    i64 checksum = 0;
};

vector<string> tokenize(const string &line);
bool is_ident(const string &tok);
bool to_int(const string &text, i64 &out);
Status parse_pairs(const vector<string> &tokens, map<string, string> &out);
Status check_keys(const string &cmd, const map<string, string> &pairs);
bool in_bounds(const string &name, i64 value);
Status decode_int(const string &name, const string &raw, i64 &out);
Status decode_mode(const string &name, const string &raw, string &out);
string lower_ascii(const string &s);

Status build_texture(const string &tid, const map<string, string> &fields, Texture &out);
Status apply_fields(const Texture &base, const map<string, string> &fields, Texture &out);
Status check_invariants(const Texture &tex);

Status collect_criteria(const map<string, string> &fields, Criteria &out);
bool matches(const Texture &tex, const Criteria &crit);
vector<Texture> sort_items(vector<Texture> items, const string &key, const string &order);
vector<Texture> select(const Registry &reg, const Criteria &crit);
vector<Texture> top_k(const Registry &reg, const string &key, i64 k);

vector<i64> render_pixels(const Texture &tex);
Metrics evaluate_metrics(const vector<i64> &pixels);
vector<i64> histogram(const vector<i64> &pixels);
vector<string> format_report(const Texture &tex);
vector<string> format_report_all(const Registry &reg);
vector<string> format_filter(const vector<Texture> &items);
vector<string> format_leaderboard(const string &key, const vector<Texture> &items);

struct LineResult {
    vector<string> lines;
    bool stop = false;
};

LineResult handle_line(const string &text, OperationEngine &engine);
int run_session(std::istream &in, std::ostream &out);

}  // namespace engine
