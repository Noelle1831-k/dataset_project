#include "app.h"

Txn *find_txn(State *state, long long id) {
    int index = 0;
    while (index < state->txn_count) {
        if (state->txns[index].id == id) {
            return &state->txns[index];
        }
        index++;
    }
    return NULL;
}

Budget *find_budget(State *state, const char *category) {
    int index = 0;
    while (index < state->budget_count) {
        if (strcmp(state->budgets[index].cat, category) == 0) {
            return &state->budgets[index];
        }
        index++;
    }
    return NULL;
}
