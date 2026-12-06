#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace ep {

const int MAX_ID = 1000000000;
const long long MAX_AMOUNT = 1000000000LL;
const int MAX_DAY = 10000;
const int MAX_K = 1000000;
const long long MAX_LIMIT = 1000000000LL;
const int MAX_CATEGORY_LENGTH = 20;
const int MAX_HISTORY = 10000;

struct Expense {
    int id = 0;
    std::string category;
    long long amount = 0;
    int day = 0;
};

struct Store {
    std::map<int, Expense> expenses;
    std::map<std::string, long long> budgets;
};

struct HistoryEntry {
    std::string action;
    Expense expense;
    bool hasExpense = false;
    std::string category;
    long long oldLimit = -1;
    bool hadBudget = false;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Command {
    std::string op;
    std::string error;
    int id = 0;
    std::string category;
    long long amount = 0;
    long long limit = 0;
    int day = 0;
    int start = 0;
    int end = 0;
    int k = 0;
};

struct UndoResult {
    bool available = false;
    std::string action;
    std::string target;
};

Command parseLine(const std::string &line);
bool parseSignedInt(const std::string &token, long long &value);
std::string normalizeCategory(const std::string &token, bool allowAll);

bool storeContains(const Store &store, int id);
Expense *storeFind(Store &store, int id);
void storeAdd(Store &store, const Expense &expense);
bool storeRemove(Store &store, int id);
void storeReplace(Store &store, const Expense &expense);
std::vector<Expense> storeAll(const Store &store);
void storeSetBudget(Store &store, const std::string &category, long long limit);
bool storeHasBudget(const Store &store, const std::string &category);
long long storeGetBudget(const Store &store, const std::string &category);
void storeRemoveBudget(Store &store, const std::string &category);

std::string addExpense(Store &store, const Command &command, History &log);
std::string updateExpense(Store &store, const Command &command, History &log);
std::string deleteExpense(Store &store, const Command &command, History &log);
std::string setBudgetCommand(Store &store, const Command &command, History &log);

void recordAdd(History &log, const Expense &expense);
void recordUpdate(History &log, const Expense &expense);
void recordDelete(History &log, const Expense &expense);
void recordBudget(History &log, const std::string &category,
                  long long oldLimit, bool hadBudget);
UndoResult undoLast(Store &store, History &log);

std::vector<Expense> collectExpenses(const Store &store,
                                     const std::string &category,
                                     int start, int end);
std::vector<Expense> orderForQuery(const std::vector<Expense> &expenses);
std::string formatExpense(const Expense &expense);
std::vector<std::string> runQuery(const Store &store, const Command &command);

std::vector<Expense> orderTop(const std::vector<Expense> &expenses);
std::vector<Expense> selectTop(const std::vector<Expense> &expenses, int count);
std::vector<std::string> runTop(const Store &store, const Command &command);

long long medianAmount(const std::vector<Expense> &expenses);
std::vector<std::string> runReport(const Store &store, const Command &command);

}  // namespace ep

#endif
