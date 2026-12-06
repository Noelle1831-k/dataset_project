#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

constexpr long long MAX_MAGNITUDE = 9000000000000000LL;
constexpr int MAX_SOURCES = 2048;
constexpr int MAX_HISTORY = 4096;
constexpr int MAX_ID_LEN = 24;
constexpr int MAX_TOP = 10000;

struct Source {
    std::string id;
    std::string category;
    long long target;
    long long total;
    long long count;
};

struct UndoRec {
    std::string kind;
    std::string op;
    std::string id;
    std::string category;
    long long amount;
    long long count;
    long long target;
};

struct Store {
    std::vector<Source> sources;
    std::vector<UndoRec> history;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool isAsciiDigit(char ch);
bool isIdChar(char ch);
bool validId(const std::string &text);
bool parseInteger(const std::string &text, long long &out);
bool parseNonNegative(const std::string &text, long long &out);
bool parsePositive(const std::string &text, long long &out);
bool validCategory(const std::string &text);
std::string commandOf(const std::vector<std::string> &tokens);

/* store.cpp */
void storeInit(Store &store);
Source *storeFind(Store &store, const std::string &id);
bool storeHas(Store &store, const std::string &id);
bool storeCreate(Store &store, const std::string &id, const std::string &category);
bool storeRemove(Store &store, const std::string &id);
int storeSize(Store &store);
void storePush(Store &store, const UndoRec &rec);
bool storePop(Store &store, UndoRec &out);

/* mutations.cpp */
std::string applySource(Store &store, const std::string &id, const std::string &category, const std::string &targetText);
std::string applyTarget(Store &store, const std::string &id, const std::string &targetText);
std::string applyBook(Store &store, const std::string &id, const std::string &amountText);
std::string applyUnbook(Store &store, const std::string &id, const std::string &amountText);

/* history.cpp */
bool historyUndo(Store &store, std::string &op, std::string &id);
int historyDepth(Store &store);

/* query.cpp */
bool compareId(const std::string &left, const std::string &right);
std::vector<Source> gatherSources(Store &store, const std::string &category, bool filtered);
std::vector<std::string> listLines(Store &store, const std::string &category, bool filtered);
std::vector<std::string> showLines(Store &store, const std::string &id);
std::vector<std::string> filterLines(Store &store, const std::string &category);

/* ranking.cpp */
std::vector<Source> rankedSources(Store &store);
std::vector<std::string> topLines(Store &store, const std::string &countText);
bool bestSource(Store &store, Source &out);

struct CatRow {
    std::string name;
    long long total;
    long long count;
};

/* analytics.cpp */
long long medianOf(std::vector<long long> values);
std::vector<CatRow> categoryTotals(Store &store);
std::vector<std::string> statsLines(Store &store);

/* main.cpp */
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);

#endif
