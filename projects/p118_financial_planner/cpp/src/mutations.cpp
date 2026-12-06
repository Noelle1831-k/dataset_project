#include "app.hpp"
using namespace std;

namespace planner {
string addTxn(State &state, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    long long amount = 0;
    long long day = 0;
    if (!parseLong(args[0], 1, MAX_ID, id) ||
        !parseLong(args[3], 0, MAX_AMOUNT, amount) ||
        !parseLong(args[4], 1, MAX_DAY, day)) {
        return "ERR ARG";
    }
    if (!validKind(args[1]) || !validCategory(args[2])) {
        return "ERR ARG";
    }
    if (findTxn(state, id) != nullptr) {
        return "ERR ID_EXISTS";
    }
    if (static_cast<int>(state.txns.size()) >= MAX_TXNS) {
        return "ERR CAPACITY";
    }
    history.record(state);
    Txn row = {id, args[1], args[2], amount, static_cast<int>(day)};
    state.txns.push_back(row);
    return "OK ADD " + to_string(id);
}

string updateTxn(State &state, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    long long amount = 0;
    long long day = 0;
    if (!parseLong(args[0], 1, MAX_ID, id) ||
        !parseLong(args[1], 0, MAX_AMOUNT, amount) ||
        !parseLong(args[2], 1, MAX_DAY, day)) {
        return "ERR ARG";
    }
    Txn *row = findTxn(state, id);
    if (row == nullptr) {
        return "ERR ID_NOT_FOUND";
    }
    history.record(state);
    row->amount = amount;
    row->day = static_cast<int>(day);
    return "OK UPDATE " + to_string(id);
}

string deleteTxn(State &state, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    if (!parseLong(args[0], 1, MAX_ID, id)) {
        return "ERR ARG";
    }
    bool found = false;
    size_t index = 0;
    for (size_t i = 0; i < state.txns.size(); i++) {
        if (state.txns[i].id == id) {
            found = true;
            index = i;
            break;
        }
    }
    if (!found) {
        return "ERR ID_NOT_FOUND";
    }
    history.record(state);
    state.txns.erase(state.txns.begin() + static_cast<long>(index));
    return "OK DEL " + to_string(id);
}

string setBudget(State &state, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    if (!validCategory(args[0])) {
        return "ERR ARG";
    }
    long long limit = 0;
    if (!parseLong(args[1], 0, MAX_AMOUNT, limit)) {
        return "ERR ARG";
    }
    Budget *current = findBudget(state, args[0]);
    if (current == nullptr && static_cast<int>(state.budgets.size()) >= MAX_BUDGETS) {
        return "ERR CAPACITY";
    }
    history.record(state);
    if (current == nullptr) {
        Budget row = {args[0], limit};
        state.budgets.push_back(row);
    } else {
        current->limit = limit;
    }
    return "OK BUDGET " + args[0] + " " + to_string(limit);
}
}
