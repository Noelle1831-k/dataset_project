#ifndef SAFESCAN_COMMON_HPP
#define SAFESCAN_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <climits>
#include <cmath>
#include <string>
#include <vector>
#include <deque>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <sstream>

namespace engine {

using i64 = long long;

constexpr i64 MAX_RISK = 10000;
constexpr i64 CLEAN_MAX = 3000;
constexpr i64 SUSPECT_MAX = 7000;
constexpr i64 OUTLIER_RISK = 9000;
constexpr i64 MAX_SIZE = 1048576;
constexpr std::size_t MAX_FILES = 64;
constexpr std::size_t MAX_JOURNAL = 32;

const std::string STATUS_CLEAN = "CLEAN";
const std::string STATUS_SUSPECT = "SUSPECT";
const std::string STATUS_INFECTED = "INFECTED";
const std::string STATUS_QUARANTINED = "QUARANTINED";

enum class Status {
    Ok = 0, BadArg, NotFound, Empty, Syntax, Bounds,
    Duplicate, NoChange, Quarantine, Journal, Limit, Unknown,
};

struct Record {
    std::string id;
    std::string path;
    i64 size_kb = 0;
    i64 risk = 0;
    int quarantine = 0;
    std::string digest;
};

struct Parsed {
    std::string verb;
    std::vector<std::string> args;
    bool valid = false;
};

struct Counts {
    std::size_t clean = 0;
    std::size_t suspect = 0;
    std::size_t infected = 0;
    std::size_t quarantined = 0;
};

struct Stats {
    std::size_t total = 0;
    Counts counts;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 max_risk = 0;
    std::size_t outliers = 0;
    std::size_t drift_count = 0;
};

std::string error_line(Status code);
std::string fingerprint(const std::string &path, i64 size_kb);
std::string base_status(i64 risk);
std::string status_of(const Record &rec);
bool drifted(const Record &rec);
int seal_flag(const Record &rec);
Record make_record(const std::string &id, const std::string &path, i64 size_kb, i64 risk);

Parsed split_line(const std::string &line);
bool parse_uint(const std::string &token, i64 low, i64 high, i64 &out);
bool parse_id(const std::string &token, std::string &out);
bool parse_path(const std::string &token, std::string &out);
bool parse_mode(const std::string &token, const std::vector<std::string> &allowed, std::string &out);

class Registry {
public:
    std::size_t size() const;
    bool has(const std::string &id) const;
    const Record *find(const std::string &id) const;
    Record *find_mut(const std::string &id);
    bool insert(const Record &rec);
    bool erase(const std::string &id);
    std::vector<Record> all() const;
    std::vector<Record> snapshot() const;
    void restore(const std::vector<Record> &rows);
    Counts counts() const;

private:
    std::unordered_map<std::string, Record> rows_;
};

class Journal {
public:
    std::size_t depth() const;
    void record(const std::vector<Record> &snap);
    bool rewind(int steps, std::vector<Record> &out);

private:
    std::deque<std::vector<Record>> stack_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> execute(const std::string &verb, const std::vector<std::string> &args);
    std::vector<std::string> do_register(const std::vector<std::string> &args);
    std::vector<std::string> do_update(const std::vector<std::string> &args);
    std::vector<std::string> do_remove(const std::vector<std::string> &args);
    std::vector<std::string> do_rollback(const std::vector<std::string> &args);

private:
    Registry &registry_;
    Journal &journal_;
};

bool is_filter_mode(const std::string &mode);
bool compare_rank(const Record &left, const Record &right);
std::vector<Record> order_records(const std::vector<Record> &rows);
bool matches(const Record &rec, const std::string &mode, i64 number, const std::string &text);
bool decode_filter(const std::string &mode, const std::string &token, i64 &number, std::string &text);
std::vector<std::string> filter_lines(const std::vector<Record> &rows, const std::string &mode,
                                      i64 number, const std::string &text);
std::vector<std::string> leaderboard_lines(const std::vector<Record> &rows, std::size_t k);

Stats compute_stats(const std::vector<Record> &rows);
std::vector<std::string> format_report(const Stats &stats);
std::string format_record(const Record &rec);

std::vector<std::string> route_command(Registry &registry, Journal &journal,
                                       const std::string &verb, const std::vector<std::string> &args,
                                       bool &stop);

}

#endif
