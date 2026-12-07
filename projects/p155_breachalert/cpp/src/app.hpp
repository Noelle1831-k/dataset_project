#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

const int MAX_ID = 1000000;
const int MAX_RISK = 10000;
const int ALERT_RISK = 9000;
const int STORE_CAPACITY = 4000;
const int HISTORY_LIMIT = 512;

struct Item {
    int iid;
    int sev;
    int risk;
    std::string asset;
    std::string state;
};

struct Store {
    int capacity;
    std::vector<Item> items;
    Store();
    int find(int iid) const;
    std::string insert(const Item &item);
    bool removeAt(int idx, Item &out);
    int count() const;
};

struct Snapshot {
    bool existed;
    int iid;
    int sev;
    int risk;
    std::string asset;
    std::string state;
    Snapshot();
    Snapshot(bool existed, const Item *item, int iid);
    Item toItem() const;
};

struct History {
    int limit;
    std::vector<Snapshot> entries;
    History();
    void record(bool existed, const Item *item, int iid);
    std::string undo(Store &store);
    int size() const;
};

struct ParseResult {
    bool ok;
    int value;
    std::string err;
    std::string text;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseSignedInt(const std::string &text, long long &out);
ParseResult parseId(const std::string &text);
ParseResult parseSev(const std::string &text);
ParseResult parseRisk(const std::string &text);
ParseResult parseState(const std::string &text);
ParseResult parseAsset(const std::string &text);
ParseResult parseFilterState(const std::string &text);

std::string doAdd(Store &store, History &history, int iid, int sev, int risk,
                  const std::string &asset, const std::string &state);
std::string doUpdate(Store &store, History &history, int iid, int sev, int risk,
                     const std::string &state);
std::string doDelete(Store &store, History &history, int iid);

std::vector<std::string> cmdQuery(const Store &store, const std::string &state, int minRisk);
std::vector<std::string> cmdScan(const Store &store, const std::string &prefix, int minRisk);
std::vector<std::string> cmdAlerts(const Store &store);

std::vector<Item> rankedItems(const Store &store);
std::vector<std::string> cmdTop(const Store &store, int k);
int rankPosition(const Store &store, int iid);

int median(std::vector<int> values);
std::vector<std::string> cmdStats(const Store &store);

std::vector<std::string> handle(const std::vector<std::string> &tokens,
                                Store &store, History &history);

#endif
