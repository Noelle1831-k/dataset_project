#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Item {
    std::string ident;
    std::string title;
    std::string category;
    int year;
    int rating;
    int bookmark;
    int highlight;
    std::vector<std::string> notes;

    Item(const std::string &newIdent, const std::string &newTitle,
         const std::string &newCategory, int newYear, int newRating);
    Item clone() const;
    int noteCount() const;
};

struct Store {
    int capacity;
    std::map<std::string, Item> items;

    explicit Store(int newCapacity = 256);
    int count() const;
    Item *find(const std::string &ident);
    const Item *find(const std::string &ident) const;
    bool exists(const std::string &ident) const;
    bool insert(const Item &item);
    bool remove(const std::string &ident);
    std::map<std::string, Item> cloneData() const;
    void restoreData(const std::map<std::string, Item> &data);
    std::vector<Item> allItems() const;
};

struct Frame {
    std::string action;
    std::map<std::string, Item> data;

    Frame(const std::string &newAction, const std::map<std::string, Item> &newData);
};

class History {
public:
    explicit History(int newLimit = 64);
    void record(const Store &store, const std::string &action);
    int size() const;
    std::string undo(Store &store);
    void clear();

private:
    int limit;
    std::vector<Frame> frames;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &token, int &value);
bool validId(const std::string &token);
bool validText(const std::string &token, int limit);
std::string lowerAscii(const std::string &text);
bool containsText(const std::string &haystack, const std::string &needle);
bool inRange(int value, int low, int high);

std::string addItem(Store &store, History &history, const std::vector<std::string> &args);
std::string editItem(Store &store, History &history, const std::vector<std::string> &args);
std::string deleteItem(Store &store, History &history, const std::vector<std::string> &args);

std::vector<std::string> runSearch(Store &store, const std::vector<std::string> &args);
std::vector<std::string> runRank(Store &store, const std::vector<std::string> &args);
std::vector<std::string> runStats(Store &store, const std::vector<std::string> &args);
int itemScore(const Item &item);
std::string summarize(Store &store, const std::string &category, bool filtered);

int main(void);

#endif
