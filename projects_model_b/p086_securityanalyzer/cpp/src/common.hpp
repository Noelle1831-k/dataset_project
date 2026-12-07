#ifndef SECURITY_ANALYZER_COMMON_HPP
#define SECURITY_ANALYZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
using std::map;
using std::string;
using std::vector;

constexpr i64 MAX_ASSETS = 512;
constexpr i64 MAX_FINDINGS = 2048;

struct Fields {
    map<string, string> kv;
    bool has(const string &key) const;
    string get(const string &key) const;
};

struct ParseResult {
    bool ok = false;
    string command;
    Fields fields;
};

ParseResult parse_line(const string &line);
bool decode_int(const string &raw, i64 &out);
bool in_range(i64 value, i64 low, i64 high);
bool decode_word(const string &raw, std::size_t limit, string &out);
bool decode_upper(const string &raw, const vector<string> &choices, string &out);

i64 weight_of(const string &sev);
bool is_severity(const string &sev);

struct Finding {
    string asset_id;
    string cve;
    string sev;
    i64 cvss = 0;
    bool open = true;
    i64 risk() const;
};

struct Asset {
    string id;
    string host;
    i64 crit = 50;
    map<string, Finding> findings;
    vector<Finding> open_rows() const;
    i64 closed_count() const;
    i64 risk() const;
    i64 posture() const;
    string top_severity() const;
};

struct Entry {
    int kind = 0;  // 0 register, 1 finding, 2 patch
    string asset_id;
    string cve;
};

struct Registry {
    map<string, Asset> assets;
    Asset *find(const string &id);
    const Asset *find(const string &id) const;
    void add(const Asset &asset);
    void remove(const string &id);
    i64 count_assets() const;
    i64 count_findings() const;
    i64 count_open() const;
    i64 count_closed() const;
    i64 total_risk() const;
};

struct Journal {
    vector<Entry> entries;
    Registry *registry = nullptr;
    void record_register(const string &id);
    void record_finding(const string &id, const string &cve);
    void record_patch(const string &id, const string &cve);
    std::size_t size() const;
    bool undo_last();
    std::size_t rollback(std::size_t count);
};

struct OpResult {
    bool ok = true;
    string code;
    vector<string> lines;
    static OpResult fail(const string &reason);
    static OpResult output(vector<string> out);
};

struct Engine {
    Registry *registry;
    Journal *journal;
    Engine(Registry *reg, Journal *jrn);
    OpResult do_register(const Fields &fields);
    OpResult do_finding(const Fields &fields);
    OpResult do_patch(const Fields &fields);
};

struct Query {
    string sev;
    string asset_id;
    int status = -1;  // -1 any, 0 open, 1 closed
    i64 cvss_min = 0;
    bool has_cvss = false;
};

vector<Finding> collect_rows(const Registry &registry);
vector<Finding> filter_rows(const Registry &registry, const Query &query);

struct Ranked {
    const Asset *asset = nullptr;
    i64 risk = 0;
    i64 open = 0;
};

vector<Ranked> leaderboard(const Registry &registry, i64 limit);
void row_totals(const vector<Finding> &rows, i64 &open_count, i64 &risk_sum);

struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 spread = 0;
    i64 outliers = 0;
};

Stats summarise(const vector<i64> &values);
string format_asset(const Asset &asset);
string format_finding(const Finding &finding);
string format_stats(const Stats &stats);

bool extra_keys(const Fields &fields, std::initializer_list<const char *> allowed);

struct Cli {
    Registry registry;
    Journal journal;
    Engine engine;
    Cli();
    OpResult do_filter(const Fields &fields);
    OpResult do_report(const Fields &fields);
    OpResult do_leaderboard(const Fields &fields);
    OpResult do_rollback(const Fields &fields);
    bool dispatch(const string &line, OpResult &result, bool &stop);
};

}  // namespace engine

#endif
