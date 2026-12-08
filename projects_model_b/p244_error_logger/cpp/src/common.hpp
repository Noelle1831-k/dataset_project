#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;
using Lines = std::vector<std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, State, Range, Unknown, Syntax };

struct ProtocolError {
    Status status;
    std::string code;
    ProtocolError(Status value, std::string text) : status(value), code(std::move(text)) {}
};

struct Record {
    std::string id;
    std::string project;
    std::string module;
    std::string severity;
    std::string status;
    std::string msg;
    i64 occurrences = 0;
    i64 created = 0;
    i64 updated = 0;
};

struct Snapshot {
    i64 tick = 0;
    std::vector<Record> records;
};

struct Parsed {
    std::string command;
    Args args;
};

const Lines &severity_names();
bool valid_severity(const std::string &value);
bool valid_status(const std::string &value);
i64 severity_points(const std::string &value);
i64 risk_score(const Record &record, i64 tick);
std::string risk_band(i64 score);
Record make_record(const std::string &id, const std::string &project,
                   const std::string &module, const std::string &severity,
                   i64 occurrences, const std::string &msg, i64 tick);

std::string decode_name(const std::string &value, std::size_t limit = 24);
std::string decode_message(const std::string &value);
i64 decode_int(const std::string &value, i64 minimum = 0, i64 maximum = 100000);
bool tokenize_line(const std::string &line, Parsed &out);
void require_keys(const Args &args, const Lines &allowed, const Lines &required = {});

class Registry {
public:
    bool has(const std::string &error_id) const;
    bool add(const Record &record);
    Record *get(const std::string &error_id);
    const Record *get(const std::string &error_id) const;
    std::vector<Record> all() const;
    std::size_t count() const;
    std::size_t project_total() const;
    i64 bump_tick();
    i64 tick() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

private:
    std::unordered_map<std::string, Record> items_;
    std::unordered_map<std::string, std::size_t> projects_;
    std::vector<std::string> order_;
    i64 tick_ = 0;
};

class JournalLog {
public:
    void record(const Snapshot &snapshot);
    std::size_t size() const;
    bool empty() const;
    bool rewind(i64 steps, Snapshot &out);
    std::size_t depth() const;

private:
    std::vector<Snapshot> snapshots_;
};

struct OpsResult {
    bool ok;
    Lines lines;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    OpsResult register_error(const Args &args);
    OpsResult update_error(const Args &args);
    OpsResult resolve_error(const Args &args);
    OpsResult rollback(const Args &args);

private:
    Registry &registry_;
    JournalLog &journal_;
    std::string severity_arg(const Args &args) const;
};

using Filters = std::map<std::string, std::string>;
Filters parse_filters(const Args &args, bool allow_empty);
bool filter_matches(const Record &record, const Filters &filters);
Lines filter_records(const Registry &registry, const Args &args);
Lines leaderboard(const Registry &registry, const Args &args);

struct Metrics {
    i64 total = 0;
    i64 open = 0;
    i64 resolved = 0;
    i64 projects = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
    i64 outliers = 0;
    i64 tick = 0;
};

i64 median_value(std::vector<i64> values);
i64 percentile_value(std::vector<i64> values, i64 percent);
Metrics compute_metrics(const Registry &registry);
Lines format_report(const Metrics &stats);
Lines format_record(const Record &record, i64 tick);

int run_stream(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
