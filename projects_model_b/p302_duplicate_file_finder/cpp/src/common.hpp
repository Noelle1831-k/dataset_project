#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Duplicate, Empty, Range, Syntax };
constexpr i64 MAX_SIZE = 2000000000LL;
constexpr i64 MAX_ACTIVE = 1000;
constexpr i64 MAX_TOP = 20;
constexpr i64 MAX_LIMIT = 50;
constexpr i64 MAX_ROLLBACK = 1000;

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(Status status);
    const char *what() const noexcept override;
    Status status() const;
private:
    Status status_;
};

struct FileRecord {
    std::string id;
    std::string name;
    i64 size = 0;
    std::string hash;
    std::string path;
};

struct Group {
    i64 size = 0;
    std::string hash;
    i64 count = 0;
    i64 reclaim = 0;
    std::string keep;
    std::vector<FileRecord> files;
};

std::string statusText(Status status);
std::string toUpper(std::string text);
void checked(const std::string &text, const std::string &allowed, size_t lo, size_t hi);
void validateId(const std::string &text);
void validateName(const std::string &text);
void validatePath(const std::string &text);
void validateHash(const std::string &text);
i64 parseUint(const std::string &raw, i64 lo, i64 hi);
bool parseLine(const std::string &line, std::string &command, Fields &fields);
void requireOnly(const Fields &fields, const std::vector<std::string> &allowed);

FileRecord createRecord(const Fields &fields);
FileRecord updateRecord(const FileRecord &record, const Fields &fields);
std::string fileLine(const FileRecord &record, bool withSize = false);
std::vector<FileRecord> sortFiles(const std::vector<FileRecord> &records);

using Snapshot = std::unordered_map<std::string, FileRecord>;
class Repository {
public:
    bool contains(const std::string &id) const;
    const FileRecord *get(const std::string &id) const;
    void add(const FileRecord &record);
    void replace(const FileRecord &record);
    void remove(const std::string &id);
    size_t size() const;
    std::vector<FileRecord> activeRecords() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
private:
    std::unordered_map<std::string, FileRecord> items_;
    i64 addedTotal_ = 0;
};

class Journal {
public:
    void record(const std::string &label, const Snapshot &snapshot);
    bool empty() const;
    size_t size() const;
    std::vector<std::string> labels() const;
    size_t rollback(size_t steps, const std::function<void(const Snapshot &)> &restore);
private:
    std::vector<std::pair<std::string, Snapshot>> entries_;
};

class OperationEngine {
public:
    std::vector<std::string> apply(const std::string &command, const Fields &fields);
    Repository repo;
    Journal journal;
private:
    std::vector<std::string> index(const Fields &fields);
    std::vector<std::string> update(const Fields &fields);
    std::vector<std::string> remove(const Fields &fields);
    std::vector<std::string> rollback(const Fields &fields);
};

struct FilterSpec {
    i64 low = 0;
    i64 high = MAX_SIZE;
    std::string name;
    std::string prefix;
    std::string hash;
    size_t limit = 20;
};

FilterSpec prepareFilter(const Fields &fields);
std::vector<FileRecord> filterRecords(const std::vector<FileRecord> &records, const FilterSpec &spec);
std::vector<Group> buildGroups(const std::vector<FileRecord> &records);
std::pair<i64, i64> totals(const std::vector<Group> &groups);
std::vector<Group> topGroups(const std::vector<Group> &groups, size_t top);

struct Stats {
    i64 files = 0, groups = 0, duplicates = 0, reclaim = 0;
    i64 mean = 0, median = 0, p90 = 0, outliers = 0, rate = 0;
};
Stats computeStats(const std::vector<FileRecord> &records, const std::vector<Group> &groups);
std::pair<std::string, size_t> prepareReport(const Fields &fields);
std::vector<std::string> renderGroups(const std::vector<FileRecord> &records, size_t top);
std::vector<std::string> renderStats(const std::vector<FileRecord> &records);
std::vector<std::string> renderFilter(const std::vector<FileRecord> &matches, size_t limit);

} // namespace engine
