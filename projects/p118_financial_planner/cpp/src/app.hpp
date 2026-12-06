#ifndef APP_HPP
#define APP_HPP
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <climits>
#include <cctype>

namespace planner {
const long long MAX_AMOUNT = 1000000000000LL;
const long long MAX_ID = 1000000000LL;
const int MAX_DAY = 31;
const int MAX_CATEGORY = 15;
const int MAX_TXNS = 512;
const int MAX_BUDGETS = 64;
const int MAX_HISTORY = 64;

struct Txn {
    long long id;
    std::string kind;
    std::string cat;
    long long amount;
    int day;
};

struct Budget {
    std::string cat;
    long long limit;
};

struct State {
    std::vector<Txn> txns;
    std::vector<Budget> budgets;
};

struct History {
    std::vector<State> frames;
    void record(const State &state);
    bool undo(State &state);
    int depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseLong(const std::string &token, long long low, long long high, long long &value);
bool validCategory(const std::string &token);
bool validKind(const std::string &token);

Txn *findTxn(State &state, long long id);
const Txn *findTxn(const State &state, long long id);
Budget *findBudget(State &state, const std::string &category);
const Budget *findBudget(const State &state, const std::string &category);

std::string addTxn(State &state, History &history, const std::vector<std::string> &args);
std::string updateTxn(State &state, History &history, const std::vector<std::string> &args);
std::string deleteTxn(State &state, History &history, const std::vector<std::string> &args);
std::string setBudget(State &state, History &history, const std::vector<std::string> &args);
std::string queryTxns(const State &state, const std::vector<std::string> &args);

std::map<std::string, long long> spentByCategory(const State &state);
std::vector<std::pair<std::string, long long> > topCategories(const State &state, int count);
long long basisPoints(long long spent, long long limit);
std::string budgetStatus(long long spent, long long limit);
std::string buildReport(const State &state);
}
#endif
