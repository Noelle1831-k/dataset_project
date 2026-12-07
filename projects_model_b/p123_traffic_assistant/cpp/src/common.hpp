#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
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

enum class Status { Ok, BadArg, Range, NotFound, Duplicate, Empty, NoRoute, Syntax };

struct Failure {
    Status status;
};

void fail(Status status);
std::string statusText(Status status);

i64 idiv(i64 numerator, i64 denominator);
bool hasKey(const std::map<std::string, std::string> &pairs, const std::string &key);

struct Segment {
    std::string sid;
    std::string a;
    std::string b;
    std::string cls;
    i64 length = 0;
    i64 flow = 0;
    i64 accidents = 0;
    i64 quality = 100;

    i64 speed() const;
    i64 travelTime() const;
    i64 weight(const std::string &pref) const;
    bool congested() const;
};

Segment buildSegment(const std::string &sid, const std::string &a, const std::string &b,
                     const std::string &cls, i64 length, i64 quality);
std::string renderSegment(const Segment &seg);

bool parseLine(const std::string &line, std::string &verb,
               std::map<std::string, std::string> &pairs);
i64 decodeInt(const std::map<std::string, std::string> &pairs, const std::string &key,
              i64 low, i64 high, bool required, i64 fallback = 0);
std::string decodeName(const std::map<std::string, std::string> &pairs,
                       const std::string &key, bool node);
std::string decodeEnum(const std::map<std::string, std::string> &pairs,
                       const std::string &key, const std::vector<std::string> &allowed,
                       bool required, const std::string &fallback = "");

// --- registry -------------------------------------------------------------
struct Snapshot {
    i64 rev = 0;
    std::vector<Segment> segs;
};

class Registry {
public:
    bool has(const std::string &sid) const;
    const Segment *find(const std::string &sid) const;
    Segment *find(const std::string &sid);
    void put(const Segment &seg);
    bool drop(const std::string &sid);
    std::size_t count() const;
    std::vector<std::string> ids() const;
    std::vector<Segment> ordered() const;
    i64 bump();
    i64 revision() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);

private:
    std::unordered_map<std::string, Segment> items_;
    i64 rev_ = 0;
};

// --- journal --------------------------------------------------------------
class JournalLog {
public:
    JournalLog();
    void record(const Snapshot &snap);
    i64 depth() const;
    bool canRewind(i64 steps) const;
    Snapshot rewind(i64 steps);
    std::size_t entries() const;

private:
    std::vector<Snapshot> snaps_;
};


// --- operations -----------------------------------------------------------
class OperationEngine {
public:
    std::string registerSegment(const std::map<std::string, std::string> &pairs);
    std::string updateSegment(const std::map<std::string, std::string> &pairs);
    std::string removeSegment(const std::map<std::string, std::string> &pairs);
    std::string inspectSegment(const std::map<std::string, std::string> &pairs);
    std::string rollback(const std::map<std::string, std::string> &pairs);
    Registry &repo();
    const Registry &repo() const;
    JournalLog &journal();

private:
    void commit();
    Registry repo_;
    JournalLog journal_;
    std::vector<std::string> alerts_;
};

// --- search ---------------------------------------------------------------
i64 applyFilter(const Registry &repo, const std::map<std::string, std::string> &pairs,
                std::vector<Segment> &rows);
bool findRoute(const Registry &repo, const std::string &src, const std::string &dst,
               const std::string &pref, i64 &cost, i64 &hops,
               std::vector<std::string> &path);

// --- metrics --------------------------------------------------------------
i64 lowerMedian(const std::vector<i64> &values);
i64 percentileLower(const std::vector<i64> &values, i64 numerator, i64 denominator);
void buildReport(const Registry &repo, std::vector<std::string> &out);

} // namespace engine
