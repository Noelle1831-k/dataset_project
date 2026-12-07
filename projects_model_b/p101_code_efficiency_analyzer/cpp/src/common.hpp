#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::vector<std::pair<std::string, std::string>>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
    explicit Fault(std::string value) : code(std::move(value)) {}
};

struct Record {
    i64 rid = 0;
    std::string lang;
    i64 time = 0;
    i64 space = 0;
    i64 loops = 0;
    i64 depth = 0;
    i64 seq = 0;
};

class Registry {
public:
    bool contains(i64 rid) const;
    bool add(const Record &record);
    bool replace(const Record &record);
    const Record *get(i64 rid) const;
    Record *get_mut(i64 rid);
    bool remove(i64 rid);
    std::vector<Record> records() const;
    std::size_t size() const;
    i64 next_seq();
    i64 mutations() const { return mutations_; }
    void count_mutation() { mutations_ += 1; }

private:
    std::unordered_map<i64, Record> items_;
    i64 seq_ = 0;
    i64 mutations_ = 0;
};

enum class EntryKind { Register, Update, Remove };

struct Entry {
    EntryKind kind = EntryKind::Register;
    i64 rid = 0;
    bool has_before = false;
    bool has_after = false;
    Record before;
    Record after;
};

class Journal {
public:
    void push(EntryKind kind, i64 rid, const Record *before, const Record *after);
    std::size_t depth() const { return entries_.size(); }
    int rollback(Registry &registry, int limit);
    std::string describe() const;

private:
    bool invert(Registry &registry, const Entry &entry);
    std::deque<Entry> entries_;
    i64 replays_ = 0;
};

class Engine {
public:
    Engine(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}
    std::vector<std::string> run_register(const Fields &fields);
    std::vector<std::string> run_update(const Fields &fields);
    std::vector<std::string> run_remove(const Fields &fields);
    std::vector<std::string> run_rollback(const Fields &fields);

private:
    Registry &registry_;
    Journal &journal_;
};

bool split_line(const std::string &raw, std::string &verb,
                std::vector<std::string> &tokens);
Fields parse_pairs(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &text, i64 low, i64 high);
const std::string &require_field(const Fields &fields, const char *key);
std::string require_choice(const Fields &fields, const char *key,
                           std::initializer_list<const char *> options);
void reject_extra(const Fields &fields, std::initializer_list<const char *> allowed);
bool has_field(const Fields &fields, const char *key);

bool is_lang(const std::string &value);
bool is_class(const std::string &value);
bool is_sort(const std::string &value);
bool is_metric(const std::string &value);
std::string classify(i64 ops);
std::string verdict(i64 score);
i64 efficiency(const Record &record);
i64 total_units(const Record &record);
Record build_record(i64 rid, const std::string &lang, i64 time, i64 space,
                    i64 loops, i64 depth, i64 seq);

struct FilterSpec {
    bool has_lang = false;
    std::string lang;
    bool has_class = false;
    std::string cls;
    bool has_min = false;
    i64 min_eff = 0;
    bool has_max = false;
    i64 max_eff = 0;
    std::string sort = "id";
    bool desc = false;
};

struct BoardArgs {
    int top = 0;
    std::string metric = "eff";
};

FilterSpec read_spec(const Fields &fields);
bool accepts(const Record &record, const FilterSpec &spec);
i64 sort_value(const Record &record, const std::string &key);
std::vector<Record> select(const std::vector<Record> &records, const FilterSpec &spec);
std::vector<Record> leaderboard(const std::vector<Record> &records,
                                const std::string &metric, int top);
BoardArgs read_board_args(const Fields &fields);

struct Stats {
    std::size_t count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

Stats compute_stats(const std::vector<Record> &records);
std::string render_row(const Record &record);
std::string render_rank(int position, const Record &record,
                        const std::string &metric, i64 value);
std::string render_report(const Record &record);
std::string render_inspect(const Stats &stats, const Registry &registry,
                           const Journal &journal);
std::string render_filter_header(std::size_t count);
std::string render_board_header(std::size_t count, const std::string &metric);

}  // namespace engine
