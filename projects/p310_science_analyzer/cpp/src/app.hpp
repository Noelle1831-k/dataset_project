#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

constexpr long long kMinValue = -1000000;
constexpr long long kMaxValue = 1000000;
constexpr std::size_t kMaxIdLength = 31;
constexpr std::size_t kMaxMetricLength = 31;

struct Item {
    std::string ident;
    std::string metric;
    long long value;
};

struct Store {
    std::vector<Item> items;
};

struct HistoryEntry {
    std::string kind;
    std::string ident;
    Item item;
    long long old_value;
    bool has_item;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Statistics {
    long long count;
    long long total;
    long long minimum;
    long long maximum;
    long long mean;
    long long median;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &out,
                  long long low = kMinValue, long long high = kMaxValue);
bool isIdentifier(const std::string &text);
bool isMetric(const std::string &text);
std::string normalizeMetric(const std::string &text);
std::string commandName(const std::string &text);
bool arityOk(const std::vector<std::string> &tokens, std::size_t expected);

Item *storeFind(Store &store, const std::string &ident);
bool storeAdd(Store &store, const Item &item);
bool storeRemove(Store &store, const std::string &ident, Item &removed);
bool storeUpdate(Store &store, const std::string &ident, long long value,
                 long long &old_value);
void storeRestore(Store &store, const Item &item);
std::vector<Item> storeForMetric(const Store &store, const std::string &metric);
std::vector<std::string> storeMetrics(const Store &store);
std::size_t storeSize(const Store &store);

void historyRecordAdd(History &history, const Item &item);
void historyRecordUpdate(History &history, const std::string &ident,
                         long long old_value);
void historyRecordDelete(History &history, const Item &item);
bool historyEmpty(const History &history);
bool historyUndo(Store &store, History &history, HistoryEntry &action);
std::size_t historyDepth(const History &history);

std::vector<std::string> mutateAdd(Store &store, History &history,
                                   const std::string &ident,
                                   const std::string &metric, long long value);
std::vector<std::string> mutateUpdate(Store &store, History &history,
                                      const std::string &ident, long long value);
std::vector<std::string> mutateDelete(Store &store, History &history,
                                      const std::string &ident);
std::vector<std::string> mutateUndo(Store &store, History &history);

std::vector<std::string> itemLines(const std::vector<Item> &items);
std::vector<std::string> queryList(Store &store, const std::string &metric);
std::vector<std::string> queryRank(Store &store, const std::string &metric,
                                   long long count);

void rankSortDescending(std::vector<Item> &items);
void rankSortAscending(std::vector<Item> &items);
std::vector<Item> rankByDeviation(const std::vector<Item> &items,
                                  long long center);
std::vector<Item> rankTopK(std::vector<Item> items, long long count);

long long truncDiv(long long numerator, long long denominator);
long long medianOfSorted(const std::vector<long long> &values);
Statistics computeStats(Store &store, const std::string &metric);
std::vector<std::string> analyticsStats(Store &store, const std::string &metric);
std::vector<std::string> analyticsOutliers(Store &store,
                                           const std::string &metric,
                                           long long factor);
std::vector<std::string> analyticsReport(Store &store);
std::vector<std::string> dispatchCommand(Store &store, History &history,
                                         const std::vector<std::string> &tokens);

#endif
