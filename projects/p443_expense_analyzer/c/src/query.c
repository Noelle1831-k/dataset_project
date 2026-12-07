#include "app.h"

long long query_total(Store *st) {
    long long total = 0;
    int i = 0;
    while (i < st->count) {
        total += st->items[i]->amount;
        i++;
    }
    return total;
}

int query_rows(Store *st, Row *rows, int max) {
    char names[MAX_ROWS][CAT_MAX];
    long long sums[MAX_ROWS];
    int n = store_totals(st, names, sums, max);
    int i = 0;
    while (i < n) {
        Row *row = &rows[i];
        memset(row, 0, sizeof(Row));
        strncpy(row->name, names[i], CAT_MAX - 1);
        row->spend = sums[i];
        row->budget = store_get_budget(st, names[i]);
        row->delta = row->budget - row->spend;
        i++;
    }
    int b = 0;
    while (b < st->budget_count && n < max) {
        const char *cat = st->budgets[b].name;
        bool seen = false;
        int j = 0;
        while (j < n) {
            if (strcmp(rows[j].name, cat) == 0) {
                seen = true;
                break;
            }
            j++;
        }
        if (!seen) {
            Row *row = &rows[n];
            memset(row, 0, sizeof(Row));
            strncpy(row->name, cat, CAT_MAX - 1);
            row->spend = 0;
            row->budget = st->budgets[b].cents;
            row->delta = row->budget;
            n++;
        }
        b++;
    }
    return n;
}

int query_over_budget(Store *st) {
    char names[MAX_ROWS][CAT_MAX];
    long long sums[MAX_ROWS];
    int n = store_totals(st, names, sums, MAX_ROWS);
    int over = 0;
    int i = 0;
    while (i < n) {
        if (sums[i] > store_get_budget(st, names[i])) {
            over++;
        }
        i++;
    }
    return over;
}
