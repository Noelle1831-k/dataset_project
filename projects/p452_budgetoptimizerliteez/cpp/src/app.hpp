#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_ITEMS = 1024;
const int MAX_GOALS = 64;
const int MAX_HISTORY = 1000;
const long long MAX_PARSE = 1000000000000000LL;
const long long MAX_MONEY = 1000000000LL;

struct Entry {
    int eid;
    char kind;
    std::string cat;
    long long cents;
    int day;
};

struct HistRecord {
    std::string tag;
    int eid;
    long long oldCents;
    int oldDay;
    std::string cat;
    bool hadGoal;
    long long oldLimit;
    Entry snapshot;
};

struct Store {
    std::vector<Entry> items;
    std::map<std::string, long long> goals;
    std::vector<HistRecord> hist;
    std::map<int, int> index;
};

std::vector<std::string> tokenizeLine(const std::string &line);
long long parseInteger(const std::string &text);
char parseKind(const std::string &text);
bool validCat(const std::string &text);
bool validId(long long value);
bool validAmount(long long value);
bool validDay(long long value);
bool validLimit(long long value);

Entry *findEntry(Store &st, int eid);
bool addEntry(Store &st, const Entry &entry);
bool removeEntry(Store &st, int eid, Entry *removed);
bool hasGoal(const Store &st, const std::string &cat);
long long goalLimit(const Store &st, const std::string &cat);
bool setGoal(Store &st, const std::string &cat, long long limit);
void removeGoal(Store &st, const std::string &cat);
std::vector<long long> expenseAmounts(const Store &st);
std::map<std::string, long long> spendingByCategory(const Store &st);

bool pushHistory(Store &st, const HistRecord &record);
std::vector<std::string> handleUndo(Store &st);

std::vector<std::string> handleAdd(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleUpd(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleDel(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleGoal(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleList(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleRank(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> handleStats(Store &st);

bool listMatches(const Entry &entry, const std::string &cat, long long low, long long high);
bool rankLess(const Entry *a, const Entry *b);
long long medianOf(std::vector<long long> values);
