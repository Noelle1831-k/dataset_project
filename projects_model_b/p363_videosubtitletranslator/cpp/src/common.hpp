#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, Arg, Range, Dup, NotFound, State, Empty };

inline const char* code_of(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::Arg: return "ARG";
    case Status::Range: return "RANGE";
    case Status::Dup: return "DUP";
    case Status::NotFound: return "NOTFOUND";
    case Status::State: return "STATE";
    case Status::Empty: return "EMPTY";
    default: return "OK";
    }
}

struct CommandError {
    Status status;
};

inline const std::string OPEN = "open";
inline const std::string PARTIAL = "partial";
inline const std::string COMPLETE = "complete";
inline const std::string LOCKED = "locked";
inline const std::vector<std::string> STATUSES = {OPEN, PARTIAL, COMPLETE, LOCKED};
inline const std::vector<std::string> FORMATS = {"srt", "vtt"};
inline const std::vector<std::string> LANGS =
    {"en", "es", "fr", "de", "ja", "ko", "zh", "pt", "ru", "it"};
const i64 MAX_CUES = 400000;
const i64 MAX_CHARS = 8000000;
const i64 LOW_COVERAGE = 5000;

struct Fields {
    std::unordered_map<std::string, std::string> data;

    bool has(const std::string& key) const { return data.count(key) > 0; }

    std::string at(const std::string& key) const {
        auto it = data.find(key);
        if (it == data.end()) throw CommandError{Status::Arg};
        return it->second;
    }

    i64 length() const { return static_cast<i64>(data.size()); }
};

struct Line {
    std::string verb;
    Fields fields;
};

struct Project {
    std::string pid;
    std::string video;
    std::string src;
    std::string dst;
    std::string fmt;
    i64 cues = 0;
    i64 chars = 0;
    i64 cost = 0;
    i64 rev = 0;
    std::string status;
    i64 coverage = 0;
    i64 segs = 0;
};

struct Snapshot {
    i64 cues = 0;
    i64 chars = 0;
    i64 cost = 0;
    i64 rev = 0;
    std::string fmt;
    std::string status;
    i64 coverage = 0;
    i64 segs = 0;
};

struct Totals {
    i64 count = 0;
    i64 cues = 0;
    i64 chars = 0;
    i64 cost = 0;
};

// lexer.cpp
Line parse_line(const std::string& raw);
i64 parse_int(const std::string& raw, i64 low, i64 high);
std::string parse_word(const std::string& raw, size_t low_len = 1,
                       size_t high_len = 24);
std::string parse_enum(const std::string& raw,
                       const std::vector<std::string>& allowed);
void has_only(const Fields& fields, const std::vector<std::string>& allowed);
void require_fields(const Fields& fields, const std::vector<std::string>& names);

// domain.cpp
i64 unit_cost(i64 cues, i64 chars);
i64 coverage_bps(i64 segs, i64 cues);
std::string classify(i64 segs, i64 cues);
Project build_project(const std::string& pid, const std::string& video,
                      const std::string& src, const std::string& dst,
                      const std::string& fmt, i64 cues, i64 chars);
Snapshot snapshot_of(const Project& project);
void restore_from(Project& project, const Snapshot& snap);
void refresh_cost(Project& project);

// registry.cpp
class Registry {
public:
    bool add(const Project& project);
    Project* get(const std::string& pid);
    bool remove(const std::string& pid);
    i64 count() const;
    std::vector<Project*> all_sorted();
    Totals totals() const;
    i64 added_count() const { return added_; }

private:
    std::map<std::string, Project> items_;
    i64 added_ = 0;
    i64 removed_ = 0;
};

// journal.cpp
class JournalLog {
public:
    struct Entry {
        bool created = false;
        std::string pid;
        Snapshot snap;
    };

    i64 size() const;
    void record_create(const std::string& pid);
    void record_mutation(const std::string& pid, const Snapshot& snap);
    i64 undo(Registry& registry, i64 n);
    void clear();

private:
    std::deque<Entry> entries_;
};

// ops.cpp
class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal)
        : reg(registry), jrn(journal) {}

    std::vector<std::string> create(const Fields& fields);
    std::vector<std::string> translate(const Fields& fields);
    std::vector<std::string> revise(const Fields& fields);
    std::vector<std::string> lock(const Fields& fields);
    std::vector<std::string> rollback(const Fields& fields);

    Registry& reg;
    JournalLog& jrn;
};

// search.cpp
std::vector<std::string> filter_projects(Registry& registry, const Fields& fields);
std::vector<std::string> leaderboard(Registry& registry, const Fields& fields);

// metrics.cpp
std::string render_row(const Project& project);
std::string render_project(const Project& project);
i64 median_of(std::vector<i64> values);
i64 percentile(std::vector<i64> values, i64 pct);
std::string render_totals(Registry& registry);

}  // namespace engine
