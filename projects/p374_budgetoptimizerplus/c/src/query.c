#include "app.h"

static int compare_expense(const void *left, const void *right) {
    const Expense *a = left;
    const Expense *b = right;
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    if (a->eid != b->eid) {
        return a->eid < b->eid ? -1 : 1;
    }
    return 0;
}

void report_list(State *state, char **args, int argc, Out *out) {
    int filtered = 0;
    const char *category = NULL;
    Expense *items;
    int count = 0;
    long long total = 0;
    if (argc > 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (argc == 1) {
        if (!valid_category(args[0])) {
            out_add(out, "ERR ARG");
            return;
        }
        filtered = 1;
        category = args[0];
    }
    if (state->expense_count > 0) {
        items = malloc(sizeof(Expense) * (size_t)state->expense_count);
    } else {
        items = NULL;
    }
    for (int i = 0; i < state->expense_count; i++) {
        if (filtered && strcmp(state->expenses[i].category, category) != 0) {
            continue;
        }
        items[count] = state->expenses[i];
        count += 1;
    }
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Expense), compare_expense);
    }
    for (int i = 0; i < count; i++) {
        out_addf(out, "E %d %s %lld %d", items[i].eid, items[i].category,
                 items[i].amount, items[i].day);
        total += items[i].amount;
    }
    out_addf(out, "TOTAL %d %lld", count, total);
    free(items);
}
