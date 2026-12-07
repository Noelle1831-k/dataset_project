#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Item {
    std::string id;
    long long x;
    long long y;
    long long w;
    long long h;
    long long layer;
    std::string label;
};

struct Store {
    std::map<std::string, Item> items;
    bool has(const std::string &ident) const;
    const Item *get(const std::string &ident) const;
    void put(const Item &item);
    void remove(const std::string &ident);
    long long count() const;
    std::vector<Item> ordered() const;
    std::vector<std::pair<long long, long long>> layers() const;
};

struct HistoryEntry {
    std::string op;
    std::string id;
    Item before;
    bool has_before;
};

struct History {
    std::vector<HistoryEntry> entries;
    void recordAdd(const std::string &ident);
    void recordUpdate(const Item &item);
    void recordDelete(const Item &item);
    bool empty() const;
};

struct ParsedItem {
    bool ok;
    std::string error;
    Item item;
};

struct ParsedValue {
    bool ok;
    std::string error;
    long long value;
};

struct Stats {
    long long count;
    long long total;
    long long mean;
    long long minx;
    long long miny;
    long long maxx;
    long long maxy;
    std::vector<std::pair<long long, long long>> layers;
};

struct RankRow {
    long long rank;
    std::string id;
    long long area;
};

struct Overlap {
    long long pairs;
    long long total;
    long long maximum;
    bool has_best;
    std::string first;
    std::string second;
};

std::vector<std::string> splitFields(const std::string &line);
bool parseInteger(const std::string &token, long long low, long long high, long long &value);
bool validId(const std::string &token);
bool validLabel(const std::string &token);
ParsedItem parseElement(const std::vector<std::string> &args);
ParsedValue parseLayer(const std::vector<std::string> &args);
ParsedValue parseRank(const std::vector<std::string> &args);

std::string addElement(Store &store, History &history, const Item &item);
std::string updateElement(Store &store, History &history, const Item &item);
std::string deleteElement(Store &store, History &history, const std::string &ident);
std::string applyUndo(Store &store, History &history, std::string &op, std::string &ident);

std::vector<Item> filterLayer(const std::vector<Item> &items, long long layer);
std::vector<Item> listItems(const Store &store, long long layer);
long long countLayer(const Store &store, long long layer);
bool containsLabel(const Store &store, const std::string &label);

long long elementArea(const Item &item);
std::vector<RankRow> rankSummary(const std::vector<Item> &items, long long limit);

Stats computeStats(const Store &store);
long long intersectionArea(const Item &first, const Item &second);
Overlap computeOverlap(const Store &store);

#endif
