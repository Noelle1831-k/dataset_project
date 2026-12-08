#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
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

constexpr i64 kValueMin = -1000000000LL;
constexpr i64 kValueMax = 1000000000LL;
constexpr i64 kRollbackMax = 1000;
constexpr size_t kMaxDatasets = 32;
constexpr size_t kMaxObservations = 1000;
constexpr size_t kTopKMin = 1;
constexpr size_t kTopKMax = 64;

inline const char *const kErrSyntax = "ERR SYNTAX";
inline const char *const kErrUnknown = "ERR UNKNOWN";
inline const char *const kErrBadArg = "ERR BAD_ARG";
inline const char *const kErrRange = "ERR RANGE";
inline const char *const kErrDupId = "ERR DUP_ID";
inline const char *const kErrNoId = "ERR NO_ID";
inline const char *const kErrEmpty = "ERR EMPTY";
inline const char *const kErrLimit = "ERR LIMIT";

enum class Status { Ok, BadArg, NotFound, Empty };

struct Dataset {
    string ds_id;
    string label;
    vector<i64> values;
    long long created = 0;

    size_t count() const;
    size_t distinct() const;
};

struct Snapshot {
    unordered_map<string, Dataset> datasets;
    long long observations = 0;
    long long revision = 0;
    long long next_seq = 1;
};

class Registry {
public:
    bool has(const string &ds_id) const;
    const Dataset *find(const string &ds_id) const;
    Dataset *find_mut(const string &ds_id);
    size_t size() const;
    Dataset *create(const string &ds_id, const string &label);
    bool add_value(Dataset &dataset, i64 value);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
    long long revision() const { return revision_; }
    void mark_mutation() { revision_ += 1; }

private:
    unordered_map<string, Dataset> datasets_;
    long long observations_ = 0;
    long long revision_ = 0;
    long long next_seq_ = 1;
};

class JournalLog {
public:
    void record(const Snapshot &snap, const string &op, const string &ds_id);
    size_t depth() const;
    string last_op() const;
    size_t undo(size_t count, Registry &registry);

private:
    struct Entry {
        Snapshot snapshot;
        string op;
        string ds_id;
    };
    vector<Entry> entries_;
    vector<string> audit_;
};

struct Row {
    i64 value = 0;
    long long count = 0;
};

struct Scan {
    long long inside = 0;
    long long below = 0;
    long long above = 0;
};

struct Stats {
    long long n = 0;
    long long distinct = 0;
    long long sum = 0;
    long long mean100 = 0;
    long long median100 = 0;
    long long mode = 0;
    long long min = 0;
    long long max = 0;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry) : registry_(registry) {}

    vector<string> reg_register(const string &ds_id, const string &label);
    vector<string> reg_add(const string &ds_id, i64 value);
    vector<string> reg_freq(const string &ds_id);
    vector<string> reg_leaderboard(const string &ds_id, size_t limit);
    vector<string> reg_stats(const string &ds_id);
    vector<string> reg_filter(const string &ds_id, i64 low, i64 high);
    vector<string> reg_inspect(const string &ds_id);
    vector<string> reg_rollback(size_t count);

private:
    vector<string> commit(const Snapshot &snap, const string &op,
                          const string &ds_id, vector<string> lines);

    Registry &registry_;
    JournalLog journal_;
};

bool lex_tokenize(const string &line, vector<string> &tokens);
Status lex_decode_int(const string &token, i64 &out);
bool lex_valid_id(const string &token);
bool lex_valid_label(const string &token);

i64 dom_trunc_div(i64 num, i64 den);

vector<Row> srch_frequency(const Dataset &dataset);
vector<Row> srch_leaderboard(const Dataset &dataset, size_t limit);
Scan srch_range(const Dataset &dataset, i64 low, i64 high);
std::pair<i64, i64> srch_extremes(const Dataset &dataset);

Stats met_compute(const Dataset &dataset);
string met_register(const string &ds_id, const string &label);
string met_add(const string &ds_id, i64 value, size_t total);
vector<string> met_freq(const Dataset &dataset, const vector<Row> &rows);
vector<string> met_leaderboard(const Dataset &dataset, const vector<Row> &rows,
                               size_t limit);
string met_stats(const Dataset &dataset, const Stats &stats);
string met_filter(const Dataset &dataset, i64 low, i64 high, const Scan &scan);
string met_inspect(const Dataset &dataset, long long revision, size_t depth,
                   const string &last_op);
string met_rollback(size_t undone, long long revision);

} // namespace engine

#endif
