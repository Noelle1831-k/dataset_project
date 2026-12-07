#pragma once

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MIN_PAGES = 1;
constexpr i64 MAX_PAGES = 100000;
constexpr i64 MAX_QUALITY = 1000;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Error {
    std::string code;
};

struct Span {
    i64 start = 0;
    i64 end = 0;
};

struct Source {
    std::string id;
    std::string title;
    std::string category;
    i64 pages = 0;
    i64 quality = 0;
    std::vector<Span> spans;
};

struct Snapshot {
    i64 version = 0;
    std::vector<Source> records;
};

struct Parsed {
    std::string verb;
    std::map<std::string, std::string> fields;
    std::string error;
    bool failed() const { return !error.empty(); }
};

struct SearchFilter {
    bool hasCategory = false;
    std::string category;
    bool hasMinQuality = false;
    i64 minQuality = 0;
    bool hasMaxPages = false;
    i64 maxPages = 0;
};

struct RollbackResult {
    i64 version = 0;
    i64 count = 0;
};

struct HandleResult {
    std::vector<std::string> lines;
    bool stop = false;
};

Parsed parseLine(const std::string& line);
i64 decodeInt(const std::string& raw, i64 low, i64 high);
std::string decodeId(const std::string& raw);
std::vector<std::string> requireKeys(const Parsed& parsed, std::initializer_list<std::string> names);
void optionalKeys(const Parsed& parsed, std::initializer_list<std::string> names);

bool isTextToken(const std::string& value);
std::string lowerAscii(const std::string& value);
Source makeSource(const std::string& id, const std::string& title,
                  const std::string& category, i64 pages, i64 quality);
void applyUpdate(Source& source, const std::string& field, const std::string& raw);
std::vector<Span> mergeSpan(const std::vector<Span>& spans, i64 start, i64 end);
i64 coveredUnits(const std::vector<Span>& spans);
i64 coverageBp(const std::vector<Span>& spans, i64 pages);

class Registry {
public:
    Source* find(const std::string& id);
    const Source* find(const std::string& id) const;
    void add(const Source& source);
    void replace(const Source& source);
    void remove(const std::string& id);
    i64 count() const;
    std::vector<Source> all() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
    i64 bump();
    i64 version() const;
private:
    std::map<std::string, Source> data_;
    i64 version_ = 0;
};

class Journal {
public:
    void record(const Snapshot& snapshot);
    i64 depth() const;
    bool canRestore(i64 steps) const;
    bool restore(i64 steps, Snapshot& target);
    i64 latestVersion() const;
    void clear();
private:
    std::vector<Snapshot> snapshots_;
};

class Engine {
public:
    Registry registry;
    Journal journal;
    i64 registerSource(const std::string& id, const std::string& title,
                       const std::string& category, i64 pages, i64 quality);
    i64 updateSource(const std::string& id, const std::string& field, const std::string& raw);
    i64 removeSource(const std::string& id);
    Source highlightSource(const std::string& id, i64 start, i64 end);
    RollbackResult rollback(i64 steps);
};

std::vector<Source> matchingSources(const std::vector<Source>& records, const SearchFilter& filter);
bool compareSources(const Source& left, const Source& right,
                    const std::string& field, const std::string& order);
std::vector<Source> searchSources(const std::vector<Source>& records, const SearchFilter& filter,
                                  const std::string& sortField, const std::string& order, i64 limit);

std::string formatSource(const Source& source);
i64 medianPages(const std::vector<i64>& values);
i64 p90Pages(const std::vector<i64>& values);
std::vector<std::string> reportLines(const std::vector<Source>& records, i64 version);
HandleResult handleLine(const std::string& line, Engine& engine);
}
