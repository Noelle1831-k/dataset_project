#include "app.h"

typedef struct {
    char category[MAX_CATEGORY + 1];
    long long total;
    int count;
} CategoryAggregate;

static int compare_aggregate(const void *left, const void *right) {
    const CategoryAggregate *a = left;
    const CategoryAggregate *b = right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    return strcmp(a->category, b->category);
}

void report_rank(State *state, char **args, int argc, Out *out) {
    long long limit = 0;
    long long shown;
    int capacity;
    int row_count = 0;
    CategoryAggregate *rows;
    if (argc != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!is_digits(args[0])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_bounded(args[0], 1000, &limit) || limit == 0) {
        out_add(out, "ERR RANGE");
        return;
    }
    capacity = state->expense_count > 0 ? state->expense_count : 1;
    rows = malloc(sizeof(CategoryAggregate) * (size_t)capacity);
    if (rows == NULL) {
        exit(1);
    }
    for (int i = 0; i < state->expense_count; i++) {
        const Expense *expense = &state->expenses[i];
        int found = -1;
        for (int j = 0; j < row_count; j++) {
            if (strcmp(rows[j].category, expense->category) == 0) {
                found = j;
                break;
            }
        }
        if (found >= 0) {
            rows[found].total += expense->amount;
            rows[found].count += 1;
        } else {
            memset(&rows[row_count], 0, sizeof(CategoryAggregate));
            strncpy(rows[row_count].category, expense->category, MAX_CATEGORY);
            rows[row_count].category[MAX_CATEGORY] = '\0';
            rows[row_count].total = expense->amount;
            rows[row_count].count = 1;
            row_count += 1;
        }
    }
    if (row_count > 1) {
        qsort(rows, (size_t)row_count, sizeof(CategoryAggregate), compare_aggregate);
    }
    shown = row_count < limit ? (long long)row_count : limit;
    for (long long position = 0; position < shown; position++) {
        out_addf(out, "R %lld %s %lld %d", position + 1, rows[position].category,
                 rows[position].total, rows[position].count);
    }
    out_addf(out, "END %lld", shown);
    free(rows);
}
