#include "app.hpp"
using namespace std;

namespace planner {
Txn *findTxn(State &state, long long id) {
    for (size_t i = 0; i < state.txns.size(); i++) {
        if (state.txns[i].id == id) {
            return &state.txns[i];
        }
    }
    return nullptr;
}

const Txn *findTxn(const State &state, long long id) {
    for (size_t i = 0; i < state.txns.size(); i++) {
        if (state.txns[i].id == id) {
            return &state.txns[i];
        }
    }
    return nullptr;
}

Budget *findBudget(State &state, const string &category) {
    for (size_t i = 0; i < state.budgets.size(); i++) {
        if (state.budgets[i].cat == category) {
            return &state.budgets[i];
        }
    }
    return nullptr;
}

const Budget *findBudget(const State &state, const string &category) {
    for (size_t i = 0; i < state.budgets.size(); i++) {
        if (state.budgets[i].cat == category) {
            return &state.budgets[i];
        }
    }
    return nullptr;
}
}
