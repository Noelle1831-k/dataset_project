#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>

const long long MAX_MONEY = 1000000000LL;
const long long MAX_BALANCE = 1000000000000LL;
const int MAX_ID = 1000000;
const int MAX_DAY = 365;
const int MAX_CATEGORY = 16;

struct Expense {
    int eid;
    std::string category;
    long long amount;
    int day;
};

struct Goal {
    int gid;
    long long target;
    long long monthly;
    long long saved = 0;
};

struct UndoRecord {
    std::string kind;
    int id = 0;
    long long amount = 0;
    int day = 0;
    std::string category;
    bool hasPrev = false;
    long long prev = 0;
    Expense expense{0, "", 0, 0};
};

struct State {
    bool initialized = false;
    long long balance = 0;
    std::map<int, Expense> expenses;
    std::map<std::string, long long> budgets;
    std::map<int, Goal> goals;

    bool hasExpense(int eid) const;
    Expense *getExpense(int eid);
    void addExpense(const Expense &expense);
    void dropExpense(int eid);

    bool hasGoal(int gid) const;
    Goal *getGoal(int gid);
    void addGoal(const Goal &goal);
    void dropGoal(int gid);

    long long categorySpend(const std::string &category) const;
    int categoryCount(const std::string &category) const;
    long long totalSpend() const;
    long long remaining() const;
};

struct History {
    std::vector<UndoRecord> records;

    void push(const UndoRecord &record);
    bool empty() const;
    UndoRecord pop();
};

std::vector<std::string> splitLine(const std::string &line);
bool isDigits(const std::string &text);
bool parseBounded(const std::string &text, long long limit, long long &out);
bool parseId(const std::string &text, int &out);
bool parseMoney(const std::string &text, long long &out);
bool parseDay(const std::string &text, int &out);
bool validCategory(const std::string &text);

std::vector<std::string> cmdSetup(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmdAdd(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdUpd(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdDel(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdBudget(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdGoal(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdSave(State &state, History &history, const std::vector<std::string> &args);
std::vector<std::string> cmdUndo(State &state, History &history, const std::vector<std::string> &args);

std::vector<std::string> reportList(State &state, const std::vector<std::string> &args);
std::vector<std::string> reportRank(State &state, const std::vector<std::string> &args);
std::vector<std::string> reportStats(State &state);
std::vector<std::string> reportGoals(State &state);
std::vector<std::string> reportRec(State &state);

std::string undoLabel(const UndoRecord &record);
std::string applyUndo(const UndoRecord &record, State &state);

#endif
