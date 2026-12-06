#ifndef SECURIFY_APP_HPP
#define SECURIFY_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Record {
    int id;
    int severity;
    std::string category;
    std::string source;
    Record() : id(0), severity(0) {}
};

struct Snapshot {
    std::string kind;
    int id;
    bool has_before;
    bool has_after;
    Record before;
    Record after;
    Snapshot() : id(0), has_before(false), has_after(false) {}
};

class Store {
public:
    bool exists(int record_id) const;
    bool fetch(int record_id, Record &out) const;
    void add(const Record &record);
    bool update(const Record &record);
    bool remove(int record_id);
    std::vector<Record> all() const;
    int count() const;
private:
    std::map<int, Record> records;
};

class History {
public:
    void record(const std::string &kind, int record_id, const Record *before, const Record *after);
    bool pop(Snapshot &out);
    int depth() const;
    bool empty() const;
private:
    std::vector<Snapshot> stack;
};

struct RecordParse {
    bool ok;
    std::string error;
    Record record;
    RecordParse() : ok(false) {}
};

struct IdParse {
    bool ok;
    std::string error;
    int value;
    IdParse() : ok(false), value(0) {}
};

struct ListParse {
    bool ok;
    std::string error;
    std::string category;
    int low;
    int high;
    ListParse() : ok(false), low(0), high(0) {}
};

struct NumberParse {
    bool ok;
    std::string error;
    int value;
    NumberParse() : ok(false), value(0) {}
};

bool parse_integer(const std::string &text, long long &value);
std::string uppercase(const std::string &text);
bool parse_category(const std::string &text, bool allow_all, std::string &out);
bool parse_source(const std::string &text);
RecordParse parse_record(const std::vector<std::string> &args);
IdParse parse_id(const std::vector<std::string> &args);
ListParse parse_list(const std::vector<std::string> &args);
NumberParse parse_limit(const std::vector<std::string> &args, int maximum);
NumberParse parse_capacity(const std::vector<std::string> &args);
const std::vector<std::string> &category_order();
int category_weight(const std::string &category);

std::string add_record(Store &store, History &history, const Record &record);
std::string update_record(Store &store, History &history, const Record &record);
std::string delete_record(Store &store, History &history, int record_id);
std::string undo_last(Store &store, History &history);
int churn(Store &store, History &history, const std::vector<Record> &additions,
          const std::vector<int> &deletions);

bool predicate(const Record &record, const std::string &category, int low, int high);
std::vector<Record> filter_records(const Store &store, const std::string &category,
                                   int low, int high);
std::vector<Record> scan_sources(const Store &store, const std::string &fragment);
std::vector<int> category_scan(const Store &store, const std::string &category);

int risk_score(const Record &record, const std::map<std::string, int> &occurrences);
struct Ranked {
    Record record;
    int score;
    Ranked() : score(0) {}
};
std::vector<Ranked> ranked_records(const std::vector<Record> &records,
                                   const std::map<std::string, int> &occurrences,
                                   int limit);
struct Plan {
    int value;
    int cost;
    std::vector<int> chosen;
    Plan() : value(0), cost(0) {}
};
Plan plan_response(const std::vector<Record> &records,
                   const std::map<std::string, int> &occurrences, int capacity);

std::map<std::string, int> source_occurrences(const std::vector<Record> &records);
int median_severity(std::vector<int> values);
struct Stats {
    int count;
    int total;
    int mean;
    int median;
    int maximum;
    int minimum;
    int undo;
    std::map<std::string, int> categories;
    Stats() : count(0), total(0), mean(0), median(0), maximum(0), minimum(0), undo(0) {}
};
Stats build_stats(const std::vector<Record> &records, int undo_depth);
std::vector<std::string> category_report(const Stats &stats);

#endif
