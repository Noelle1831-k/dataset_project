#include "app.h"

typedef struct {
    char cat[MAX_CAT];
    long long spent;
} CatTotal;

static int compare_amounts(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

static int compare_totals(const void *left, const void *right) {
    const CatTotal *a = (const CatTotal *)left;
    const CatTotal *b = (const CatTotal *)right;
    if (a->spent != b->spent) {
        return a->spent > b->spent ? -1 : 1;
    }
    return strcmp(a->cat, b->cat);
}

static int compare_goal_names(const void *left, const void *right) {
    const Goal *a = *(const Goal *const *)left;
    const Goal *b = *(const Goal *const *)right;
    return strcmp(a->cat, b->cat);
}

static int collect_totals(Store *st, CatTotal *totals) {
    int n_totals = 0;
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        Item *entry = &st->items[pos];
        if (entry->kind != 'E') {
            continue;
        }
        int found = -1;
        int scan;
        for (scan = 0; scan < n_totals; scan += 1) {
            if (strcmp(totals[scan].cat, entry->cat) == 0) {
                found = scan;
                break;
            }
        }
        if (found < 0) {
            found = n_totals;
            snprintf(totals[found].cat, MAX_CAT, "%s", entry->cat);
            totals[found].spent = 0;
            n_totals += 1;
        }
        totals[found].spent += entry->cents;
    }
    return n_totals;
}

static long long total_for(CatTotal *totals, int n_totals, const char *cat) {
    int pos;
    for (pos = 0; pos < n_totals; pos += 1) {
        if (strcmp(totals[pos].cat, cat) == 0) {
            return totals[pos].spent;
        }
    }
    return 0;
}

void handle_stats(Store *st) {
    long long income = 0;
    long long expense = 0;
    int income_count = 0;
    int expense_count = 0;
    long long amounts[MAX_ITEMS];
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        Item *entry = &st->items[pos];
        if (entry->kind == 'I') {
            income += entry->cents;
            income_count += 1;
        } else {
            expense += entry->cents;
            amounts[expense_count] = entry->cents;
            expense_count += 1;
        }
    }
    long long mean = expense_count > 0 ? expense / expense_count : 0;
    long long median = 0;
    if (expense_count > 0) {
        qsort(amounts, (size_t)expense_count, sizeof(long long), compare_amounts);
        median = amounts[(expense_count - 1) / 2];
    }
    CatTotal totals[MAX_ITEMS];
    int n_totals = collect_totals(st, totals);
    const char *top_cat = "-";
    long long top_spent = 0;
    for (pos = 0; pos < n_totals; pos += 1) {
        long long spent = totals[pos].spent;
        if (spent > top_spent || (spent == top_spent && (strcmp(top_cat, "-") == 0
                || strcmp(totals[pos].cat, top_cat) < 0))) {
            top_cat = totals[pos].cat;
            top_spent = spent;
        }
    }
    int over = 0;
    for (pos = 0; pos < st->n_goals; pos += 1) {
        Goal *goal = &st->goals[pos];
        if (total_for(totals, n_totals, goal->cat) > goal->limit) {
            over += 1;
        }
    }
    printf("STATS income %lld\n", income);
    printf("STATS expense %lld\n", expense);
    printf("STATS net %lld\n", income - expense);
    printf("STATS counts %d %d\n", income_count, expense_count);
    printf("STATS mean %lld\n", mean);
    printf("STATS median %lld\n", median);
    printf("STATS goals %d %d\n", st->n_goals, over);
    printf("STATS top %s %lld\n", top_cat, top_spent);

    qsort(totals, (size_t)n_totals, sizeof(CatTotal), compare_totals);
    for (pos = 0; pos < n_totals; pos += 1) {
        long long points = 0;
        if (expense > 0) {
            points = (totals[pos].spent * 10000) / expense;
        }
        printf("BREAK %s %lld %lld\n", totals[pos].cat, totals[pos].spent, points);
    }

    Goal *ordered[MAX_GOALS];
    for (pos = 0; pos < st->n_goals; pos += 1) {
        ordered[pos] = &st->goals[pos];
    }
    qsort(ordered, (size_t)st->n_goals, sizeof(Goal *), compare_goal_names);
    for (pos = 0; pos < st->n_goals; pos += 1) {
        long long spent = total_for(totals, n_totals, ordered[pos]->cat);
        if (spent > ordered[pos]->limit) {
            printf("ALERT %s %lld %lld\n", ordered[pos]->cat, spent, ordered[pos]->limit);
        }
    }
}
