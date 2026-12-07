#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok, Syntax, UnknownCommand, BadId, BadGroup, BadValue,
    BadTag, BadArg, Duplicate, NotFound, EmptyHistory, Capacity, Internal
};

struct ProtocolError {
    Status status;
};

inline const char* status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::UnknownCommand: return "UNKNOWN_COMMAND";
        case Status::BadId: return "BAD_ID";
        case Status::BadGroup: return "BAD_GROUP";
        case Status::BadValue: return "BAD_VALUE";
        case Status::BadTag: return "BAD_TAG";
        case Status::BadArg: return "BAD_ARG";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::EmptyHistory: return "EMPTY_HISTORY";
        case Status::Capacity: return "CAPACITY";
        case Status::Internal: return "INTERNAL";
        default: return "OK";
    }
}

struct Command {
    std::string cmd;
    std::vector<std::string> args;
};

struct Lexed {
    bool blank = false;
    bool exit = false;
    Command command;
};

struct Record {
    i64 id = 0;
    std::string group;
    i64 value = 0;
    std::string tag;
};

struct Snapshot {
    std::unordered_map<i64, Record> records;
    i64 revision = 0;
};

class Registry {
public:
    const Record* get(i64 id) const;
    void add(const Record& record);
    void update(const Record& record);
    void remove(i64 id);
    std::vector<Record> ordered() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& state);
    i64 revision() const;
    std::size_t size() const;
private:
    std::unordered_map<i64, Record> records_;
    i64 revision_ = 0;
};

class Journal {
public:
    void capture(const Registry& registry);
    int rollback(Registry& registry, int steps);
    std::size_t depth() const;
private:
    std::deque<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> handle(const std::string& command,
                                    const std::vector<std::string>& args);
private:
    std::vector<std::string> add(const std::vector<std::string>& args);
    std::vector<std::string> update(const std::vector<std::string>& args);
    std::vector<std::string> remove(const std::vector<std::string>& args);
    std::vector<std::string> rollback(const std::vector<std::string>& args);
    Registry& registry_;
    Journal& journal_;
};

struct Stats {
    i64 count = 0;
    i64 min = 0;
    i64 max = 0;
    i64 range = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 mode = 0;
};

Lexed split_line(const std::string& raw);
i64 parse_integer(const std::string& text, i64 low, i64 high, Status status);
std::map<std::string, std::string> parse_options(
    const std::vector<std::string>& args, const std::set<std::string>& allowed);
Record make_record(const std::string& id_text, const std::string& group,
                   const std::string& value_text, const std::string& tag);
std::string require_token(const std::string& text, Status status);
std::string row_line(const Record& record);
Stats numeric_stats(const std::vector<Record>& records);

class SearchService {
public:
    explicit SearchService(const Registry& registry);
    std::vector<std::string> filter_lines(const std::vector<std::string>& args) const;
    std::vector<std::string> leaderboard_lines(const std::vector<std::string>& args) const;
private:
    const Registry& registry_;
};

class MetricsService {
public:
    explicit MetricsService(const Registry& registry);
    std::vector<std::string> summary_lines(const std::vector<std::string>& args) const;
private:
    const Registry& registry_;
};
}  // namespace engine
