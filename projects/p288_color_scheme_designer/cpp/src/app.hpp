#ifndef P288_APP_HPP
#define P288_APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Item {
    std::string id;
    int hue;
    int sat;
    int bri;
    std::string name;
};

struct HistoryRecord {
    std::string op;
    std::string id;
    bool hasPrev;
    Item prev;
};

struct Store {
    std::map<std::string, Item> items;
    std::vector<HistoryRecord> history;
};

const int MAX_ITEMS = 64;
const int MAX_HISTORY = 256;
const int HUE_ANCHOR = 210;

std::vector<std::string> splitLine(const std::string &line);
bool parseIntStrict(const std::string &token, long long &out);
bool inRange(long long value, long long low, long long high);
bool parseId(const std::string &token, std::string &out);
bool parseName(const std::string &token, std::string &out);
bool parseField(const std::string &token, std::string &out);

int countOf(const Store &store);
bool hasItem(const Store &store, const std::string &id);
Item *getItem(Store &store, const std::string &id);
void insertItem(Store &store, const Item &item);
bool removeItem(Store &store, const std::string &id, Item &removed);
bool pushHistory(Store &store, const HistoryRecord &record);
bool popHistory(Store &store, HistoryRecord &out);
std::vector<std::string> sortedIds(const Store &store);
bool canAdd(const Store &store);

int colorDistance(int hue);
int scoreOf(const Item &item);
bool validateLimit(const std::string &token, int &out);
std::vector<std::string> rankItems(Store &store, int limit);

std::vector<std::string> addItem(Store &store, const std::vector<std::string> &args);
std::vector<std::string> setItem(Store &store, const std::vector<std::string> &args);
std::vector<std::string> delItem(Store &store, const std::vector<std::string> &args);

bool verifyRecord(const HistoryRecord &record);
std::string applyInverse(Store &store, const HistoryRecord &record);
std::vector<std::string> undo(Store &store);

bool matchesItem(const Item &item, int low, int high, int minSat);
bool validateRange(long long low, long long high, long long minSat,
                   int &outLow, int &outHigh, int &outSat);
std::vector<std::string> runQuery(Store &store, int low, int high, int minSat);
std::vector<std::string> collectStats(Store &store);

#endif
