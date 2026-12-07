#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

using i64 = long long;

namespace engine {

constexpr size_t ID_MAX = 32;
constexpr size_t TITLE_MAX = 48;
constexpr size_t CATEGORY_MAX = 20;
constexpr i64 PAGES_MIN = 1;
constexpr i64 PAGES_MAX = 5000;
constexpr i64 RATING_MIN = 0;
constexpr i64 RATING_MAX = 10000;
constexpr i64 MINUTES_MIN = 1;
constexpr i64 MINUTES_MAX = 1440;
constexpr size_t JOURNAL_MAX = 4096;

enum class Status {
    Ok = 0,
    Syntax = 1,
    BadArg = 2,
    BadCmd = 3,
    Duplicate = 4,
    NotFound = 5,
    Empty = 6,
    Full = 7
};

const char *statusText(Status status);

struct Summary {
    std::string sid;
    std::string title;
    std::string category;
    i64 pages = 0;
    i64 rating = 0;
    i64 minutes = 0;
};

struct JournalEntry {
    std::string op;
    Summary snapshot;
};

struct JournalLog {
    std::vector<JournalEntry> entries;
    i64 pushes = 0;
    i64 pops = 0;
    bool push(const std::string &op, const Summary &snapshot);
    bool pop(JournalEntry &out);
    size_t depth() const;
    void clear();
};

struct Registry {
    std::map<std::string, Summary> items;
    i64 adds = 0;
    i64 updates = 0;
    i64 removes = 0;
    bool contains(const std::string &sid) const;
    const Summary *find(const std::string &sid) const;
    bool insert(const Summary &summary);
    bool remove(const std::string &sid);
    size_t count() const;
    std::vector<Summary> records() const;
};

struct Patch {
    bool has_title = false;
    bool has_category = false;
    bool has_pages = false;
    bool has_rating = false;
    bool has_minutes = false;
    std::string title;
    std::string category;
    i64 pages = 0;
    i64 rating = 0;
    i64 minutes = 0;
};

struct OperationEngine {
    Registry registry;
    JournalLog journal;
};

struct RollbackResult {
    Status status = Status::Ok;
    std::string sid;
    std::string op;
};

struct Criteria {
    bool has_category = false;
    bool has_term = false;
    bool has_min_rating = false;
    bool has_max_rating = false;
    bool has_min_minutes = false;
    bool has_max_minutes = false;
    std::string category;
    std::string term;
    i64 min_rating = 0;
    i64 max_rating = 0;
    i64 min_minutes = 0;
    i64 max_minutes = 0;
};

struct ReportStats {
    i64 count = 0;
    i64 pages = 0;
    i64 minutes = 0;
    i64 mean_rating = 0;
    i64 median_rating = 0;
    i64 min_rating = 0;
    i64 max_rating = 0;
};

std::vector<std::string> splitWords(const std::string &line);
bool parsePairs(const std::vector<std::string> &words,
                std::map<std::string, std::string> &pairs);
bool unknownKeys(const std::map<std::string, std::string> &pairs,
                 const std::vector<std::string> &allowed);
bool parseUint(const std::string &text, i64 &value);
bool decodeUint(const std::map<std::string, std::string> &pairs,
                const std::string &key, i64 low, i64 high, i64 &value);

bool validWord(const std::string &text, size_t limit, bool allowPunct);
bool validId(const std::string &text);

Status applyAdd(OperationEngine &engine, const Summary &summary);
Status applyUpdate(OperationEngine &engine, const std::string &sid,
                   const Patch &patch);
Status applyRemove(OperationEngine &engine, const std::string &sid);
RollbackResult applyRollback(OperationEngine &engine);

bool matches(const Summary &record, const Criteria &criteria);
bool compareRecords(const Summary &left, const Summary &right);
std::vector<Summary> filterRecords(const std::vector<Summary> &records,
                                   const Criteria &criteria);
std::vector<Summary> leaderboard(const std::vector<Summary> &records,
                                 size_t limit);

ReportStats computeReport(const std::vector<Summary> &records);
std::string formatRow(const Summary &record);
std::string formatRank(size_t position, const Summary &record);
std::string formatReport(const ReportStats &stats);

}  // namespace engine
