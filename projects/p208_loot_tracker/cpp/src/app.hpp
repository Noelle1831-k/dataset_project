#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_ITEMS = 4096;
const int MAX_QTY = 9999;
const int MAX_VALUE = 999999;
const int MAX_EXPIRES = 99999;
const int MAX_HISTORY = 200;
const int MAX_LIMIT = 1000;

struct Item {
    int id;
    std::string name;
    std::string cat;
    int qty;
    int value;
    int expires;
    long long total() const;
    std::string status() const;
};

struct Store {
    std::vector<Item> items;
    int revision;
    Store();
    int find(int item_id) const;
    bool has(int item_id) const;
    Item *get(int item_id);
    const Item *peek(int item_id) const;
    void put(const Item &item);
    bool drop(int item_id);
    bool atCapacity() const;
    int size() const;
    std::vector<int> ids() const;
    long long totalValue() const;
    long long totalQty() const;
    int countExpired() const;
};

struct HistoryEntry {
    std::string kind;
    int id;
    Item item;
    std::vector<std::pair<int, int> > touched;
    HistoryEntry();
};

struct History {
    std::vector<HistoryEntry> entries;
    int dropped;
    History();
    void push(const HistoryEntry &entry);
    bool pop(HistoryEntry &out);
    bool restore(const HistoryEntry &entry, Store &store);
};

struct Reply {
    std::string err;
    std::vector<std::string> lines;
    HistoryEntry entry;
    bool recorded;
    Reply();
};

struct ListPlan {
    std::string cat;
    std::string sortKey;
    int limit;
    std::string substr;
    ListPlan();
};

bool isDigitChar(char ch);
bool parseIntStrict(const std::string &text, long long &out);
bool isToken(const std::string &text);
bool inRange(long long value, long long low, long long high);
std::vector<std::string> tokenize(const std::string &line);
void parseCommand(const std::string &line, std::string &cmd, std::vector<std::string> &args);
bool parseFields(const std::vector<std::string> &tokens, int count, std::vector<long long> &out);
std::string lowerAscii(const std::string &text);

Item buildItem(long long item_id, const std::string &name, const std::string &cat,
               long long qty, long long value, long long expires, bool &ok);

bool compareItems(const Item &a, const Item &b, const std::string &key);
std::vector<Item> sortItems(const std::vector<Item> &items, const std::string &key);
int bestIndex(const std::vector<Item> &items);
std::vector<Item> topK(const std::vector<Item> &items, int limit);

bool parseList(const std::vector<std::string> &tokens, ListPlan &plan);
bool matchCategory(const Item &item, const std::string &cat);
bool matchName(const Item &item, const std::string &substr);
std::vector<Item> filterItems(Store &store, const std::string &cat, const std::string &substr);
std::string formatRow(const Item &item);
Reply runList(Store &store, const std::vector<std::string> &tokens);

long long medianValue(std::vector<long long> values);
long long meanValue(long long value_sum, int count);
std::vector<std::string> runStats(Store &store);

Reply addItem(Store &store, const std::vector<std::string> &tokens);
Reply updateItem(Store &store, const std::vector<std::string> &tokens);
Reply removeItem(Store &store, const std::vector<std::string> &tokens);
Reply tickItems(Store &store, const std::vector<std::string> &tokens);

bool undoLast(Store &store, History &journal, std::string &kind, std::string &err);
std::vector<std::string> runStream(const std::string &text);
void dispatch(Store &store, History &journal, const std::string &cmd,
              const std::vector<std::string> &args, std::vector<std::string> &out, bool &stop);
