#include "app.hpp"

#include <algorithm>

using namespace std;

static vector<string> overdraftWarning(State &state, const string &category) {
    map<string, long long>::const_iterator it = state.budgets.find(category);
    if (it == state.budgets.end()) {
        return vector<string>();
    }
    long long spend = state.categorySpend(category);
    if (spend > it->second) {
        return vector<string>{"WARN OVER " + category + " " + to_string(spend) + " " + to_string(it->second)};
    }
    return vector<string>();
}

vector<string> cmdSetup(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    if (state.initialized) {
        return {"ERR ALREADY"};
    }
    if (!isDigits(args[0])) {
        return {"ERR ARG"};
    }
    long long balance = 0;
    if (!parseBounded(args[0], MAX_BALANCE, balance)) {
        return {"ERR RANGE"};
    }
    state.initialized = true;
    state.balance = balance;
    return {"OK SETUP " + to_string(balance)};
}

vector<string> cmdAdd(State &state, History &history, const vector<string> &args) {
    if (args.size() != 4) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (!isDigits(args[0]) || !validCategory(args[1]) || !isDigits(args[2]) || !isDigits(args[3])) {
        return {"ERR ARG"};
    }
    int eid = 0;
    long long amount = 0;
    int day = 0;
    if (!parseId(args[0], eid) || !parseMoney(args[2], amount) || amount == 0 || !parseDay(args[3], day)) {
        return {"ERR RANGE"};
    }
    if (state.hasExpense(eid)) {
        return {"ERR DUP"};
    }
    Expense expense{eid, args[1], amount, day};
    state.addExpense(expense);
    UndoRecord record;
    record.kind = "ADD";
    record.id = eid;
    history.push(record);
    vector<string> lines{"OK ADD " + to_string(eid) + " " + to_string(state.categorySpend(expense.category))};
    vector<string> warning = overdraftWarning(state, expense.category);
    lines.insert(lines.end(), warning.begin(), warning.end());
    return lines;
}

vector<string> cmdUpd(State &state, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (!isDigits(args[0]) || !isDigits(args[1]) || !isDigits(args[2])) {
        return {"ERR ARG"};
    }
    int eid = 0;
    long long amount = 0;
    int day = 0;
    if (!parseId(args[0], eid) || !parseMoney(args[1], amount) || amount == 0 || !parseDay(args[2], day)) {
        return {"ERR RANGE"};
    }
    Expense *expense = state.getExpense(eid);
    if (expense == nullptr) {
        return {"ERR NOENT"};
    }
    UndoRecord record;
    record.kind = "UPD";
    record.id = eid;
    record.amount = expense->amount;
    record.day = expense->day;
    history.push(record);
    expense->amount = amount;
    expense->day = day;
    vector<string> lines{"OK UPD " + to_string(eid) + " " + to_string(state.categorySpend(expense->category))};
    vector<string> warning = overdraftWarning(state, expense->category);
    lines.insert(lines.end(), warning.begin(), warning.end());
    return lines;
}

vector<string> cmdDel(State &state, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (!isDigits(args[0])) {
        return {"ERR ARG"};
    }
    int eid = 0;
    if (!parseId(args[0], eid)) {
        return {"ERR RANGE"};
    }
    Expense *expense = state.getExpense(eid);
    if (expense == nullptr) {
        return {"ERR NOENT"};
    }
    UndoRecord record;
    record.kind = "DEL";
    record.id = eid;
    record.expense = *expense;
    history.push(record);
    state.dropExpense(eid);
    return {"OK DEL " + to_string(eid)};
}

vector<string> cmdBudget(State &state, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (!validCategory(args[0]) || !isDigits(args[1])) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parseBounded(args[1], MAX_MONEY, limit)) {
        return {"ERR RANGE"};
    }
    string category = args[0];
    map<string, long long>::iterator it = state.budgets.find(category);
    UndoRecord record;
    record.kind = "BUDGET";
    record.category = category;
    record.hasPrev = it != state.budgets.end();
    if (record.hasPrev) {
        record.prev = it->second;
    }
    history.push(record);
    if (limit == 0) {
        state.budgets.erase(category);
    } else {
        state.budgets[category] = limit;
    }
    return {"OK BUDGET " + category + " " + to_string(limit)};
}

vector<string> cmdGoal(State &state, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    for (const string &token : args) {
        if (!isDigits(token)) {
            return {"ERR ARG"};
        }
    }
    int gid = 0;
    long long target = 0;
    long long monthly = 0;
    if (!parseId(args[0], gid) || !parseMoney(args[1], target) || !parseMoney(args[2], monthly)) {
        return {"ERR RANGE"};
    }
    if (target == 0 || monthly == 0) {
        return {"ERR RANGE"};
    }
    if (state.hasGoal(gid)) {
        return {"ERR DUP"};
    }
    Goal goal;
    goal.gid = gid;
    goal.target = target;
    goal.monthly = monthly;
    state.addGoal(goal);
    UndoRecord record;
    record.kind = "GOAL";
    record.id = gid;
    history.push(record);
    long long months = (target + monthly - 1) / monthly;
    return {"OK GOAL " + to_string(gid) + " " + to_string(months)};
}

vector<string> cmdSave(State &state, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (!isDigits(args[0]) || !isDigits(args[1])) {
        return {"ERR ARG"};
    }
    int gid = 0;
    long long amount = 0;
    if (!parseId(args[0], gid) || !parseMoney(args[1], amount) || amount == 0) {
        return {"ERR RANGE"};
    }
    Goal *goal = state.getGoal(gid);
    if (goal == nullptr) {
        return {"ERR NOENT"};
    }
    if (goal->saved + amount > MAX_MONEY) {
        return {"ERR RANGE"};
    }
    goal->saved += amount;
    UndoRecord record;
    record.kind = "SAVE";
    record.id = gid;
    record.amount = amount;
    history.push(record);
    long long pct = goal->saved * 10000 / goal->target;
    if (pct > 10000) {
        pct = 10000;
    }
    string status = goal->saved >= goal->target ? "DONE" : "SAVING";
    return {"OK SAVE " + to_string(gid) + " " + to_string(goal->saved) + " "
            + to_string(pct) + " " + status};
}

vector<string> cmdUndo(State &state, History &history, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    if (history.empty()) {
        return {"ERR EMPTY"};
    }
    UndoRecord record = history.pop();
    return {"OK UNDO " + applyUndo(record, state)};
}
