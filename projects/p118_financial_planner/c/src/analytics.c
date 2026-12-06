#include "app.h"

void build_report(const State *state, char *out, size_t cap) {
    long long income = 0;
    long long expense = 0;
    int expense_count = 0;
    int index = 0;
    while (index < state->txn_count) {
        const Txn *row = &state->txns[index];
        if (strcmp(row->kind, "IN") == 0) {
            income += row->amount;
        } else {
            expense += row->amount;
            expense_count++;
        }
        index++;
    }
    long long average = expense_count > 0 ? expense / expense_count : 0;
    size_t used = (size_t)snprintf(out, cap,
        "REPORT TXNS=%d INCOME=%lld EXPENSE=%lld NET=%lld AVG_EXP=%lld",
        state->txn_count, income, expense, income - expense, average);
    CatSpend spends[MAX_TXNS];
    int spend_count = collect_spends(state, spends, MAX_TXNS);
    sort_spends(spends, spend_count);
    Budget budgets[MAX_BUDGETS];
    int budget_count = state->budget_count;
    index = 0;
    while (index < budget_count) {
        budgets[index] = state->budgets[index];
        index++;
    }
    index = 1;
    while (index < budget_count) {
        Budget key = budgets[index];
        int inner = index - 1;
        while (inner >= 0 && strcmp(budgets[inner].cat, key.cat) > 0) {
            budgets[inner + 1] = budgets[inner];
            inner--;
        }
        budgets[inner + 1] = key;
        index++;
    }
    long long total_limit = 0;
    int over_count = 0;
    index = 0;
    while (index < budget_count) {
        total_limit += budgets[index].limit;
        long long spent = 0;
        int scan = 0;
        while (scan < spend_count) {
            if (strcmp(spends[scan].cat, budgets[index].cat) == 0) {
                spent = spends[scan].spent;
                break;
            }
            scan++;
        }
        if (strcmp(budget_status(spent, budgets[index].limit), "OVER") == 0) {
            over_count++;
        }
        index++;
    }
    used += (size_t)snprintf(out + used, cap - used, "\nBUDGETS %d %lld %d",
                             budget_count, total_limit, over_count);
    int top_count = spend_count < 3 ? spend_count : 3;
    index = 0;
    while (index < top_count) {
        long long limit = 0;
        int scan = 0;
        while (scan < budget_count) {
            if (strcmp(budgets[scan].cat, spends[index].cat) == 0) {
                limit = budgets[scan].limit;
                break;
            }
            scan++;
        }
        used += (size_t)snprintf(out + used, cap - used,
            "\nTOP %d %s %lld %lld %lld %s", index + 1, spends[index].cat,
            spends[index].spent, limit, basis_points(spends[index].spent, limit),
            budget_status(spends[index].spent, limit));
        index++;
    }
    index = 0;
    while (index < budget_count) {
        long long spent = 0;
        int scan = 0;
        while (scan < spend_count) {
            if (strcmp(spends[scan].cat, budgets[index].cat) == 0) {
                spent = spends[scan].spent;
                break;
            }
            scan++;
        }
        used += (size_t)snprintf(out + used, cap - used,
            "\nBUDGET %s %lld %lld %lld %s", budgets[index].cat,
            budgets[index].limit, spent, basis_points(spent, budgets[index].limit),
            budget_status(spent, budgets[index].limit));
        index++;
    }
}
