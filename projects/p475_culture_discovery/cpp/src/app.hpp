#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

struct Entry {
    std::string id;
    std::string title;
    std::string region;
    std::string kind;
    long long quality;
    long long popularity;
    long long visits;
};

struct Store {
    std::map<std::string, Entry> items;
};

struct Action {
    std::string action;
    std::string id;
    bool has_before;
    Entry before;
};

using History = std::vector<Action>;

struct IntResult {
    bool ok;
    long long value;
    std::string code;
};

struct Stats {
    long long count;
    long long total_quality;
    long long avg_quality;
    long long median_quality;
    long long max_quality;
    long long total_visits;
    long long avg_visits;
    long long median_visits;
    long long regions;
};

std::vector<std::string> tokenize(const std::string &line);
bool validId(const std::string &text);
bool validTitle(const std::string &text);
bool validRegion(const std::string &text);
bool isKind(const std::string &text);
bool isField(const std::string &text);
bool parseInteger(const std::string &text, long long &value);
IntResult parseQuality(const std::string &text);
IntResult parseVisits(const std::string &text);
IntResult parseCount(const std::string &text, long long upper);
std::string upperCommand(const std::string &text);

Store newStore();
Entry *storeGet(Store &store, const std::string &id);
bool storeExists(const Store &store, const std::string &id);
int storeCount(const Store &store);
bool storeFull(const Store &store);
bool storeInsert(Store &store, const Entry &entry);
bool storeRemove(Store &store, const std::string &id, Entry &removed);
std::vector<Entry> allEntries(const Store &store);
int distinctRegions(const std::vector<Entry> &entries);

History newHistory();
void recordAction(History &history, const std::string &action,
                  const std::string &id, const Entry *before, bool has_before);
bool undoLast(Store &store, History &history, Action &record);

std::string addEntry(Store &store, History &history, const Entry &entry);
std::string updateEntry(Store &store, History &history, const std::string &id,
                        const std::string &field, const std::string &value);
std::string deleteEntry(Store &store, History &history, const std::string &id);
bool undoEntry(Store &store, History &history, Action &record);

bool matchesEntry(const Entry &entry, const std::string &region,
                  const std::string &kind, long long min_quality);
std::vector<Entry> selectEntries(const Store &store, const std::string &region,
                                 const std::string &kind, long long min_quality,
                                 long long limit);
long long scoreEntry(const Entry &entry);
std::string listingRow(const Entry &entry);

std::vector<Entry> rankEntries(const Store &store, long long limit,
                               const std::string &region,
                               const std::string &kind);
std::string rankRow(long long position, const Entry &entry);
std::vector<std::string> orderedRank(const Store &store, long long limit,
                                     const std::string &region,
                                     const std::string &kind);

long long lowerMedian(const std::vector<long long> &values);
std::vector<Entry> collectSubset(const Store &store, const std::string &region,
                                 const std::string &kind);
Stats computeStats(const Store &store, const std::string &region,
                   const std::string &kind);
std::string statsLine(const Stats &stats);

#endif
