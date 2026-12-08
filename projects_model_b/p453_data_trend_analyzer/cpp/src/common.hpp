#ifndef TREND_COMMON_HPP
#define TREND_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Order, Range, Syntax };

struct Series {
    std::string ident;
    std::string label;
    std::vector<std::pair<i64, i64>> points;
};

struct JournalEntry {
    std::string kind;
    std::string ident;
    std::string label;
    i64 period = 0;
    i64 value = 0;
};

struct Tokens {
    bool valid = true;
    bool empty = false;
    std::vector<std::string> words;
};

struct Ranked {
    Series *series = nullptr;
    i64 value = 0;
};

struct Stats {
    bool valid = false;
    i64 count = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p25 = 0;
    i64 p75 = 0;
    i64 first_period = 0;
    i64 first_value = 0;
    i64 last_period = 0;
    i64 last_value = 0;
    i64 delta = 0;
};

// lexer.cpp
Tokens splitLine(const std::string &line);
bool parseI64(const std::string &text, i64 low, i64 high, i64 &out);
bool validName(const std::string &text);
bool validLabel(const std::string &text);
std::string shapeError(const std::vector<std::string> &words);

// domain.cpp
Series makeSeries(const std::string &ident, const std::string &label);
i64 latestPeriod(const Series &series);
std::size_t findIndex(const Series &series, i64 period);
bool canAppend(const Series &series, i64 period);
bool appendPoint(Series &series, i64 period, i64 value);
bool removePoint(Series &series, i64 period);
std::vector<i64> valuesOf(const Series &series);
std::vector<std::pair<i64, i64>> windowPoints(const Series &series, i64 window);

// registry.cpp
class Registry {
public:
    Series *create(const Series &series);
    Series *get(const std::string &ident);
    const Series *get(const std::string &ident) const;
    bool remove(const std::string &ident);
    void clear();
    std::vector<std::string> ids() const;
    std::vector<Series *> series();
    std::vector<const Series *> series() const;
    std::size_t count() const;
    i64 pointTotal() const;
private:
    std::map<std::string, Series> items_;
};

// journal.cpp
class JournalLog {
public:
    void record(const std::string &kind, const std::string &ident,
                i64 period, i64 value, const std::string &label);
    i64 trim(i64 steps);
    std::size_t depth() const;
    void replay(Registry &registry);
    const std::vector<JournalEntry> &entries() const;
private:
    std::vector<JournalEntry> entries_;
};
void applyEntry(Registry &registry, const JournalEntry &entry);

// ops.cpp
class OperationEngine {
public:
    OperationEngine();
    std::string registerSeries(const std::string &ident, const std::string &label);
    std::string append(const std::string &ident, i64 period, i64 value);
    std::string remove(const std::string &ident, bool has_period, i64 period);
    std::string trend(const std::string &ident, i64 window);
    std::string rollback(i64 steps);
    Registry &registry();
    const Registry &registry() const;
private:
    Registry registry_;
    JournalLog journal_;
};

// search.cpp
i64 signedDiv(i64 numerator, i64 denominator);
i64 metricValue(const Series &series, const std::string &metric, bool &eligible);
std::vector<Ranked> rankSeries(const std::vector<Series *> &items,
                               const std::string &metric, i64 topk);
std::vector<std::string> renderRank(const std::vector<Ranked> &ranked,
                                    const std::string &metric);
std::vector<Series *> selectSeries(const std::vector<Series *> &items,
                                   i64 min_points);

// metrics.cpp
bool analyze(const Series &series, Stats &stats);
std::string renderReport(const Series &series);

}  // namespace engine

#endif
