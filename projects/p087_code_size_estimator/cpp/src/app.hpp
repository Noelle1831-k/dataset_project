#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace cse {

const int MAX_FILES = 200;
const int MAX_ID_LEN = 24;

struct Entry {
    std::string id;
    std::string lang;
    std::string kind;
    int loc;
    int blank;
    int comment;
    int cplx;
};

using Snapshot = std::map<std::string, Entry>;

struct AddArgs {
    std::string id;
    std::string lang;
    std::string kind;
    int loc;
    int blank;
    int comment;
    int cplx;
};

struct SetArgs {
    std::string id;
    std::string field;
    std::string text;
    int number;
    bool numeric;
};

struct FilterArgs {
    std::string lang;
    std::string kind;
};

struct RankArgs {
    int k;
    std::string metric;
};

struct Summary {
    int files;
    int loc;
    int code;
    int blank;
    int comment;
    int cplx;
    int mean;
    int median;
    int maximum;
    int outliers;
};

struct Frame {
    std::string label;
    Snapshot before;
    Snapshot after;
};

class Store {
public:
    std::map<std::string, Entry> files;
    int revision = 0;

    int size() const;
    bool has(const std::string &fid) const;
    bool get(const std::string &fid, Entry &out) const;
    bool put(const Entry &entry);
    bool remove(const std::string &fid);
    std::vector<Entry> all_entries() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

class History {
public:
    std::vector<Frame> frames;
    int pos = 0;
    std::string last = "NONE";
    bool batch_active = false;
    Snapshot batch_before;
    int batch_ops = 0;

    void record(const std::string &label, const Snapshot &before, const Snapshot &after);
    bool begin(const Store &store);
    void note_batch();
    int commit(const Store &store);
    int rollback(Store &store);
    int undo(Store &store, int count);
    int redo(Store &store, int count);
};

Entry make_entry(const std::string &fid, const std::string &lang, const std::string &kind,
                 int loc, int blank, int comment, int cplx);
int code_lines(const Entry &entry);
bool valid_entry(const Entry &entry);
bool token_ok(const std::string &value, int max_len = MAX_ID_LEN);
std::string read_int(const std::string &token, int low, int high, int &out);

std::string parse_add(const std::vector<std::string> &parts, AddArgs &out);
std::string parse_set(const std::vector<std::string> &parts, SetArgs &out);
std::string parse_filter(const std::vector<std::string> &parts, FilterArgs &out,
                         bool allow_empty = true);
std::string parse_rank(const std::vector<std::string> &parts, RankArgs &out);
std::string parse_count(const std::vector<std::string> &parts, int &out);
std::string parse_batch(const std::vector<std::string> &parts, std::string &action);

std::string apply_add(Store &store, const std::vector<std::string> &parts);
std::string apply_set(Store &store, const std::vector<std::string> &parts);
std::string apply_del(Store &store, const std::vector<std::string> &parts);

bool matches(const Entry &entry, const std::string &lang, const std::string &kind);
std::vector<Entry> filter_entries(const Store &store, const std::string &lang,
                                  const std::string &kind);
std::vector<std::string> list_ids(const Store &store, const std::string &lang,
                                  const std::string &kind);
std::map<std::string, int> count_matches(const std::vector<Entry> &entries);

int metric_value(const Entry &entry, const std::string &metric);
std::vector<Entry> rank_entries(const Store &store, int k, const std::string &metric);
std::string format_rank(const std::vector<Entry> &entries, const std::string &metric);

Summary compute_stats(const std::vector<Entry> &entries);
std::string format_stats(const Summary &summary);

}  // namespace cse

#endif
