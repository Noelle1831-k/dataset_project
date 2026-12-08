#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Error {
    std::string code;
};

struct Provider {
    std::string ident;
    std::string mode;
    i64 base = 0;
    i64 perKm = 0;
    i64 perMin = 0;
    i64 discountBp = 0;
    i64 fare(i64 distanceM, i64 durationS) const;
};

struct Quote {
    std::string route;
    std::string provider;
    std::string mode;
    i64 fare = 0;
    bool best = false;
};

struct Registry {
    std::vector<Provider> providers;
    std::vector<Quote> quotes;
    Provider *findProvider(const std::string &ident);
    size_t findIndex(const std::string &ident) const;
    void addProvider(const Provider &provider);
    void removeProviderAt(size_t index);
    void addQuotes(const std::vector<Quote> &batch);
    void truncateQuotes(size_t count);
    size_t providerCount() const;
    size_t quoteCount() const;
};

struct JournalEntry {
    int kind = 0;
    size_t index = 0;
    i64 oldDiscount = 0;
    size_t oldCount = 0;
};

struct Journal {
    std::vector<JournalEntry> entries;
    void recordProvider(size_t index);
    void recordDiscount(size_t index, i64 oldDiscount);
    void recordQuotes(size_t oldCount);
    bool pop(JournalEntry &entry);
    size_t count() const;
};

struct Row {
    std::string ident;
    i64 wins = 0;
};

struct Stats {
    i64 count = 0;
    i64 min = 0;
    i64 max = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 routes = 0;
};

struct Engine {
    Registry registry;
    Journal journal;
    std::vector<std::string> registerProvider(const Args &args);
    std::vector<std::string> update(const Args &args);
    std::vector<std::string> quote(const Args &args);
    std::vector<std::string> rollback(const Args &args);
};

std::string parseLine(const std::string &line, Args &args);
void requireKeys(const Args &args, const std::vector<std::string> &keys);
i64 intField(const Args &args, const std::string &key, i64 low, i64 high);
std::string textField(const Args &args, const std::string &key, size_t limit);
bool validId(const std::string &value, size_t limit);
Provider registration(const Args &args);
std::pair<std::string, i64> updateRequest(const Args &args);
std::pair<std::string, size_t> filterRequest(const Args &args);
i64 kRequest(const Args &args);
i64 stepsRequest(const Args &args);
std::vector<const Quote *> filterQuotes(const std::vector<Quote> &quotes,
                                        const std::string &mode, i64 maximum);
std::vector<Row> leaderboard(const std::vector<Quote> &quotes, size_t limit);
Stats statistics(const std::vector<Quote> &quotes);
std::vector<std::string> renderQuoteLines(const std::vector<Quote> &batch);
std::string renderRollback(size_t undone, size_t remaining);
std::vector<std::string> renderFilter(const std::vector<const Quote *> &rows);
std::vector<std::string> renderLeaderboard(const std::vector<Row> &rows);
std::vector<std::string> renderReport(const Stats &stats, size_t providerCount);
}  // namespace engine
