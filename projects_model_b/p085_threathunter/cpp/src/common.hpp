#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;
using KeySet = std::unordered_set<std::string>;

enum class Status { Ok, Syntax, BadArg, NotFound, Duplicate, Empty };

struct Record {
    std::string id;
    int severity = 0;
    int confidence = 0;
    std::string status;
    std::string source;
    std::string host;
};

struct FilterSpec {
    bool hasSeverityMin = false;
    bool hasSeverityMax = false;
    bool hasConfidenceMin = false;
    bool hasConfidenceMax = false;
    int severityMin = 0;
    int severityMax = 0;
    int confidenceMin = 0;
    int confidenceMax = 0;
    std::string status;
    std::string source;
    std::string host;
    std::string sort = "id_asc";
    int limit = 100;
};

struct Metrics {
    int total = 0;
    int open = 0;
    int investigating = 0;
    int mitigated = 0;
    int closed = 0;
    int avgConfidence = 0;
    int medianConfidence = 0;
    int p90Confidence = 0;
    i64 totalRisk = 0;
    i64 maxRisk = 0;
};

extern const std::vector<std::string> STATUSES;

[[noreturn]] void fail(Status status);
std::string trim(const std::string& text);
std::vector<std::string> tokenize(const std::string& line);
Args parse_args(const std::vector<std::string>& tokens);
std::string require_arg(const Args& args, const std::string& key);
void ensure_known(const Args& args, const KeySet& allowed);
i64 decode_int(const std::string& raw);
i64 bounded(i64 value, i64 low, i64 high);
std::string decode_id(const std::string& raw);
std::string decode_text(const std::string& raw);

std::string validate_status(const std::string& value);
int validate_severity(int value);
int validate_confidence(int value);
i64 risk_score(const Record& record);
Record make_record(const Args& args);
Record apply_update(const Record& record, const Args& changes);
int compare_ids(const std::string& left, const std::string& right);

class Registry {
public:
    int size() const;
    bool add(const Record& record);
    const Record* find(const std::string& id) const;
    void put(const Record& record);
    bool erase(const std::string& id);
    std::vector<Record> values() const;
private:
    std::unordered_map<std::string, Record> records_;
};

class JournalLog {
public:
    void push(const std::string& id, const Record* before);
    int size() const;
    bool empty() const;
    void rollback(Registry& registry, int steps);
private:
    struct Entry {
        std::string id;
        bool existed = false;
        Record before;
    };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::string register_command(const std::vector<std::string>& tokens);
    std::string update_command(const std::vector<std::string>& tokens);
    std::string remove_command(const std::vector<std::string>& tokens);
    std::string rollback_command(const std::vector<std::string>& tokens);
private:
    Registry& registry_;
    JournalLog& journal_;
};

FilterSpec parse_filter(const std::vector<std::string>& tokens);
bool matches(const Record& record, const FilterSpec& spec);
std::vector<Record> ordered(std::vector<Record> records, const std::string& mode);
std::vector<Record> filter_records(const std::vector<Record>& records, const FilterSpec& spec);
int parse_leaderboard(const std::vector<std::string>& tokens);
std::vector<Record> rank_records(const std::vector<Record>& records, int top);

Metrics compute_metrics(const std::vector<Record>& records);
std::string format_summary(const Metrics& metrics);
std::string format_threat(const Record& record);

}  // namespace engine
