#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Syntax };

struct Record {
    i64 id = 0;
    std::string path;
    i64 size = 0;
    std::string category;
};

struct Request {
    std::string cmd;
    i64 id = 0;
    std::string path;
    i64 size = 0;
    std::string category;
    i64 low = 0;
    i64 high = 0;
    i64 limit = 0;
    i64 steps = 0;
};

struct Stats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
};

class Lexer {
public:
    Status parseLine(const std::string &line, Request &request) const;
private:
    static Status parseUint(const std::string &token, i64 low, i64 high,
                            i64 &value);
    static bool categoryValid(const std::string &token, bool wildcard);
    static bool pathValid(const std::string &token);
};

Status buildRecord(i64 id, const std::string &path, i64 size,
                   const std::string &category, Record &record);
std::string describe(const Record &record);
bool compareRecords(const Record &left, const Record &right);
const char *statusText(Status status);

class Registry {
public:
    Status add(const Record &record);
    void put(const Record &record);
    const Record *get(i64 id) const;
    Status discard(i64 id);
    std::size_t count() const;
    i64 totalSize() const;
    std::vector<Record> records() const;
private:
    std::unordered_map<i64, Record> items_;
};

class JournalLog {
public:
    void push(const std::string &kind, i64 id, const Record *oldRecord);
    i64 rollback(Registry &registry, i64 steps);
    std::size_t depth() const;
private:
    struct Entry {
        std::string kind;
        i64 id = 0;
        bool hadOld = false;
        Record oldRecord;
    };
    std::deque<Entry> entries_;
};

std::vector<Record> filterRecords(const std::vector<Record> &records,
                                  const std::string &category,
                                  i64 minimum, i64 maximum);
std::vector<Record> leaderboard(const std::vector<Record> &records,
                                i64 limit);

Stats summarize(const std::vector<Record> &records);
std::string reportLine(const std::vector<Record> &records);
std::vector<std::string> renderFilter(const std::vector<Record> &rows);
std::vector<std::string> renderLeaderboard(const std::vector<Record> &rows);

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Status execute(const Request &request, std::vector<std::string> &lines);
private:
    Registry &registry_;
    JournalLog &journal_;
};
}  // namespace engine
