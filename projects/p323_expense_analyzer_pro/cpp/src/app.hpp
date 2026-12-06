#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Item {
    std::string cat;
    long long amount = 0;
    long long date = 0;
};

struct Record {
    std::string kind;
    std::string id;
    std::string cat;
    long long amount = 0;
    long long date = 0;
    bool had = false;
    long long prev = 0;
};

struct Store {
    std::map<std::string, Item> items;
    std::map<std::string, long long> budgets;
    std::vector<Record> history;

    bool has(const std::string &eid) const;
    const Item &get(const std::string &eid) const;
    void put(const std::string &eid, const std::string &cat,
             long long amount, long long date);
    void remove(const std::string &eid);
    std::size_t count() const;
    long long total() const;
    std::vector<std::string> categoryNames() const;
    void setBudget(const std::string &cat, long long limit);
    bool hasBudget(const std::string &cat) const;
    long long budgetOf(const std::string &cat) const;
    void dropBudget(const std::string &cat);
};

std::vector<std::string> tokenize(const std::string &line);
std::string upperCase(const std::string &text);
bool validId(const std::string &text);
bool validCategory(const std::string &text);
bool parseAmount(const std::string &text, long long &out);
bool parseDate(const std::string &text, long long &out);
bool parseCount(const std::string &text, long long low, long long high, long long &out);
bool leapYear(int year);
int daysInMonth(int year, int month);

std::string cmdAdd(Store &store, const std::vector<std::string> &args);
std::string cmdUpdate(Store &store, const std::vector<std::string> &args);
std::string cmdDel(Store &store, const std::vector<std::string> &args);
std::string cmdBudget(Store &store, const std::vector<std::string> &args);
std::string cmdUndo(Store &store, const std::vector<std::string> &args);

void pushRecord(Store &store, const Record &record);
bool popRecord(Store &store, Record &out);
void applyInverse(Store &store, const Record &record);

std::vector<std::pair<std::string, Item> > sortedItems(const Store &store);
std::vector<std::pair<std::string, Item> > filterItems(const Store &store,
                                                       const std::string &category,
                                                       long long low, long long high);
std::vector<std::string> cmdList(Store &store, const std::vector<std::string> &args);
std::map<std::string, long long> spendByCategory(const Store &store);

std::vector<std::pair<std::string, long long> > rankedCategories(const Store &store);
std::vector<std::string> cmdRank(Store &store, const std::vector<std::string> &args);

long long medianAmount(const Store &store);
std::size_t distinctDates(const Store &store);
std::string budgetStatus(const Store &store, const std::string &category, long long total);
std::pair<std::string, long long> topCategory(const Store &store);
long long meanAmount(const Store &store, long long grand);
std::vector<std::string> cmdReport(Store &store);

#endif
