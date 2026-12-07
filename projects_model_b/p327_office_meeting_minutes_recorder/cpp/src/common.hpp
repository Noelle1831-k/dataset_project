#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::vector<std::pair<std::string, std::string>>;

enum class Status {
    Ok,
    Syntax,
    BadArg,
    Range,
    Duplicate,
    NotFound,
    Locked,
    Transition,
    Empty
};

struct ProtocolError {
    Status status;
    std::string detail;
    ProtocolError(Status code, const std::string &why) : status(code), detail(why) {}
};

std::string status_text(Status status);
const std::string *find_arg(const Args &args, const std::string &key);
bool has_arg(const Args &args, const std::string &key);
void check_schema(const Args &args, const std::vector<std::string> &required,
                  const std::vector<std::string> &optional);

std::string valid_name(const std::string &value, std::size_t maximum);
i64 parse_int(const std::string &text, i64 low, i64 high);
i64 parse_date(const std::string &text);

struct Decoded {
    std::string command;
    Args args;
};

Decoded decode_command(const std::string &line);

struct Record {
    std::string id;
    std::string title;
    std::string dept;
    std::string owner;
    i64 date = 0;
    i64 duration = 0;
    i64 attendees = 0;
    i64 actions = 0;
    i64 decisions = 0;
    std::string status = "draft";
    i64 version = 1;

    i64 score() const;
    i64 density() const;
    std::string row() const;
    std::string detail() const;
};

void assign_field(Record &record, const std::string &name, const std::string &text);
Record build_record(const Args &args);
Record apply_update(const Record &record, const Args &args);

class Registry {
public:
    Record *find(const std::string &record_id);
    const Record *find(const std::string &record_id) const;
    bool contains(const std::string &record_id) const;
    void put(const Record &record);
    bool erase(const std::string &record_id);
    std::size_t size() const;
    std::vector<Record> all() const;
    std::vector<Record> ordered() const;

private:
    std::vector<Record> rows_;
    i64 registrations_ = 0;
    i64 removals_ = 0;
};

class JournalLog {
public:
    void record(const std::string &record_id, const Record *snapshot);
    std::size_t depth(const std::string &record_id) const;
    std::vector<std::optional<Record>> consume(const std::string &record_id, i64 steps);
    std::size_t snapshot_depth_total() const;

private:
    std::unordered_map<std::string, std::vector<std::optional<Record>>> stacks_;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;

    std::vector<std::string> register_record(const Args &args);
    std::vector<std::string> update_record(const Args &args);
    std::vector<std::string> remove_record(const Args &args);
    std::vector<std::string> rollback_record(const Args &args);
    std::vector<std::string> inspect_record(const Args &args);
};

struct FilterCriteria {
    std::optional<std::string> id;
    std::optional<std::string> dept;
    std::optional<std::string> owner;
    std::optional<std::string> status;
    std::optional<i64> date_from;
    std::optional<i64> date_to;
    std::optional<i64> min_duration;
    std::optional<i64> max_duration;
    std::optional<i64> min_actions;
};

FilterCriteria compile_filters(const Args &args);
bool matches(const Record &record, const FilterCriteria &criteria);
std::vector<Record> filter_records(const std::vector<Record> &records, const Args &args);
i64 metric_value(const Record &record, const std::string &metric);

struct RankedRow {
    Record record;
    i64 value;
};

struct RankResult {
    std::string metric;
    std::size_t count = 0;
    std::vector<RankedRow> rows;
};

RankResult leaderboard(const std::vector<Record> &records, const Args &args);

i64 mean_floor(const std::vector<i64> &values);
i64 median_int(const std::vector<i64> &values);
i64 percentile_nearest_rank(const std::vector<i64> &values, i64 percentile);

struct Summary {
    i64 count = 0;
    i64 total_duration = 0;
    i64 avg_duration = 0;
    i64 median_duration = 0;
    i64 p90_duration = 0;
    i64 actions = 0;
    i64 decisions = 0;
    i64 avg_score = 0;
};

Summary summarize(const std::vector<Record> &records);
const Record *best_record(const std::vector<Record> &records);
std::vector<std::string> render_report(const std::vector<Record> &records);

}  // namespace engine
