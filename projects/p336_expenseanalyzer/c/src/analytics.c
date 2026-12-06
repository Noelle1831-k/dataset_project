#include "app.h"

static int compare_amount(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int total_of_kind(const Store *st, const char *kind) {
    long long total = 0;
    for (int i = 0; i < st->rows.count; i += 1) {
        if (strcmp(st->rows.items[i].kind, kind) == 0) {
            total += st->rows.items[i].amount;
        }
    }
    return (int)total;
}

static const char *budget_status(int expense, int limit) {
    if (limit == 0) {
        return "unset";
    }
    if (expense > limit) {
        return "over";
    }
    return "ok";
}

void analytics_stats(const Store *st) {
    int income = total_of_kind(st, "inc");
    int expense = total_of_kind(st, "exp");
    int count = 0;
    int *values = NULL;
    if (st->rows.count > 0) {
        values = (int *)malloc((size_t)st->rows.count * sizeof(int));
    }
    if (values != NULL) {
        for (int i = 0; i < st->rows.count; i += 1) {
            if (strcmp(st->rows.items[i].kind, "exp") == 0) {
                values[count] = st->rows.items[i].amount;
                count += 1;
            }
        }
        qsort(values, (size_t)count, sizeof(int), compare_amount);
    }
    int avg = 0;
    int median = 0;
    if (count > 0) {
        long long sum = 0;
        for (int i = 0; i < count; i += 1) {
            sum += values[i];
        }
        avg = (int)(sum / (long long)count);
        median = count % 2 == 1 ? values[count / 2] : values[count / 2 - 1];
    }
    char best[WORD_CAP];
    int best_total = 0;
    ranking_best_category(st, best, WORD_CAP, &best_total);
    printf("S income %d\n", income);
    printf("S expense %d\n", expense);
    printf("S net %d\n", income - expense);
    printf("S count %d\n", st->rows.count);
    printf("S avg %d\n", avg);
    printf("S median %d\n", median);
    printf("S limit %d\n", st->limit);
    printf("S status %s\n", budget_status(expense, st->limit));
    printf("S topcat %s %d\n", best, best_total);
    free(values);
}

void analytics_balance(const Store *st) {
    int income = total_of_kind(st, "inc");
    int expense = total_of_kind(st, "exp");
    int net = income - expense;
    int remaining = 0;
    if (st->limit != 0) {
        remaining = st->limit - expense;
    }
    printf("BAL %d %d %d %s\n", net, st->limit, remaining, budget_status(expense, st->limit));
}
