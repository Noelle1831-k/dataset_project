#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Item {
    int id;
    std::string category;
    long long amount;
    int day;
};

struct Action {
    std::string kind;
    int id;
    std::string category;
    long long amount;
    long long cents;
    int day;
};

struct Store {
    std::map<int, Item> items;
    std::map<std::string, long long> budgets;
};

struct Row {
    std::string name;
    long long spend;
    long long budget;
    long long delta;
};

struct Header {
    long long total;
    int categories;
    int over;
    long long avg;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseSigned(const std::string &tok, long long &out);
bool parseId(const std::string &tok, int &out);
bool parseAmount(const std::string &tok, long long &out);
bool parseDay(const std::string &tok, int &out);
bool parseBudget(const std::string &tok, long long &out);
bool parseRankK(const std::string &tok, int &out);
bool validCategory(const std::string &name);

/* store.cpp */
bool getItem(const Store &st, int id, Item &out);
void putItem(Store &st, const Item &it);
bool dropItem(Store &st, int id, Item &out);
long long setBudget(Store &st, const std::string &cat, long long cents);
long long getBudget(const Store &st, const std::string &cat);
std::map<std::string, long long> categoryTotals(const Store &st);
std::vector<Item> sortedItems(const Store &st);

/* mutations.cpp */
std::string addExpense(Store &st, int id, const std::string &cat, long long amount,
                       int day, std::vector<Action> &stack);
std::string updateExpense(Store &st, int id, long long amount, int day,
                          std::vector<Action> &stack);
std::string delExpense(Store &st, int id, std::vector<Action> &stack);
std::string setCategoryBudget(Store &st, const std::string &cat, long long cents,
                              std::vector<Action> &stack);
bool restoreAction(Store &st, const Action &act);

/* history.cpp */
void pushAction(std::vector<Action> &stack, const Action &act);
int undoLast(std::vector<Action> &stack, Store &st);
int historyDepth(const std::vector<Action> &stack);

/* query.cpp */
std::vector<Item> allItems(const Store &st);
long long totalAmount(const Store &st);
std::vector<Row> categoryRows(const Store &st);
int countOverBudget(const Store &st);
std::vector<Item> filterByCategory(const Store &st, const std::string &cat);

/* ranking.cpp */
void sortRows(std::vector<Row> &rows);
std::vector<Row> topK(const std::vector<Row> &rows, int k);
std::vector<Row> categoryRank(const Store &st, int k);
bool rowLess(const Row &a, const Row &b);

/* analytics.cpp */
Header buildReport(const std::vector<Row> &rows, long long total);
long long basisPoints(long long part, long long whole);
std::string adviceCode(long long spend, long long budget);
std::string formatHeader(const Header &h);
std::string formatCat(const Row &row, long long total);
std::vector<Row> underBudgetRows(const std::vector<Row> &rows);

/* main.cpp */
std::vector<std::string> dispatch(Store &st, std::vector<Action> &stack,
                                  const std::string &line);
int runStream(std::istream &in);

#endif
