#include "app.h"

typedef struct {
    long long count;
    long long total;
    long long average;
    long long middle;
    long long high;
    long long low;
} Stats;

typedef struct {
    char category[MAX_CATEGORY + 1];
    long long over;
    long long limit;
} Recommendation;

static int compare_amount(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

static int compare_goal(const void *left, const void *right) {
    const Goal *a = left;
    const Goal *b = right;
    long long left_product = a->saved * a->target;
    long long right_product = b->saved * b->target;
    if (left_product != right_product) {
        return left_product > right_product ? -1 : 1;
    }
    if (a->gid != b->gid) {
        return a->gid < b->gid ? -1 : 1;
    }
    return 0;
}

static int compare_recommendation(const void *left, const void *right) {
    const Recommendation *a = left;
    const Recommendation *b = right;
    if (a->over != b->over) {
        return a->over > b->over ? -1 : 1;
    }
    return strcmp(a->category, b->category);
}

static Stats compute_stats(State *state) {
    Stats stats;
    long long *amounts = NULL;
    long long total = 0;
    memset(&stats, 0, sizeof(stats));
    if (state->expense_count > 0) {
        amounts = malloc(sizeof(long long) * (size_t)state->expense_count);
        if (amounts == NULL) {
            exit(1);
        }
    }
    for (int i = 0; i < state->expense_count; i++) {
        amounts[i] = state->expenses[i].amount;
        total += state->expenses[i].amount;
    }
    if (state->expense_count == 0) {
        free(amounts);
        return stats;
    }
    qsort(amounts, (size_t)state->expense_count, sizeof(long long), compare_amount);
    stats.count = state->expense_count;
    stats.total = total;
    stats.average = total / stats.count;
    if (stats.count % 2 == 0) {
        size_t upper = (size_t)(stats.count / 2);
        stats.middle = (amounts[upper - 1] + amounts[upper]) / 2;
    } else {
        stats.middle = amounts[(size_t)(stats.count / 2)];
    }
    stats.high = amounts[stats.count - 1];
    stats.low = amounts[0];
    free(amounts);
    return stats;
}

void report_stats(State *state, Out *out) {
    Stats stats = compute_stats(state);
    int over = 0;
    out_addf(out, "STATS %lld %lld %lld %lld %lld %lld", stats.count, stats.total,
             stats.average, stats.middle, stats.high, stats.low);
    out_addf(out, "REMAIN %lld %lld", state->balance, state_remaining(state));
    for (int i = 0; i < state->budget_count; i++) {
        if (state_category_spend(state, state->budgets[i].category) > state->budgets[i].limit) {
            over += 1;
        }
    }
    out_addf(out, "BUDGETS %d %d", state->budget_count, over);
}

void report_goals(State *state, Out *out) {
    Goal *rows;
    long long saved_sum = 0;
    long long target_sum = 0;
    if (state->goal_count > 0) {
        rows = malloc(sizeof(Goal) * (size_t)state->goal_count);
        if (rows == NULL) {
            exit(1);
        }
    } else {
        rows = NULL;
    }
    for (int i = 0; i < state->goal_count; i++) {
        rows[i] = state->goals[i];
    }
    if (state->goal_count > 1) {
        qsort(rows, (size_t)state->goal_count, sizeof(Goal), compare_goal);
    }
    for (int i = 0; i < state->goal_count; i++) {
        long long months_left;
        long long pct;
        if (rows[i].saved >= rows[i].target) {
            months_left = 0;
        } else {
            months_left = (rows[i].target - rows[i].saved + rows[i].monthly - 1) / rows[i].monthly;
        }
        pct = rows[i].saved * 10000 / rows[i].target;
        if (pct > 10000) {
            pct = 10000;
        }
        out_addf(out, "G %d %lld %lld %lld %lld", rows[i].gid, rows[i].saved,
                 rows[i].target, pct, months_left);
        saved_sum += rows[i].saved;
        target_sum += rows[i].target;
    }
    out_addf(out, "SUM %d %lld %lld", state->goal_count, saved_sum, target_sum);
    free(rows);
}

void report_rec(State *state, Out *out) {
    Recommendation *rows;
    long long potential = 0;
    long long shown = 0;
    int capacity = state->budget_count > 0 ? state->budget_count : 1;
    rows = malloc(sizeof(Recommendation) * (size_t)capacity);
    if (rows == NULL) {
        exit(1);
    }
    for (int i = 0; i < state->budget_count; i++) {
        long long spend = state_category_spend(state, state->budgets[i].category);
        if (spend <= state->budgets[i].limit) {
            continue;
        }
        memset(&rows[shown], 0, sizeof(Recommendation));
        strncpy(rows[shown].category, state->budgets[i].category, MAX_CATEGORY);
        rows[shown].category[MAX_CATEGORY] = '\0';
        rows[shown].over = spend - state->budgets[i].limit;
        rows[shown].limit = state->budgets[i].limit;
        shown += 1;
    }
    if (shown > 1) {
        qsort(rows, (size_t)shown, sizeof(Recommendation), compare_recommendation);
    }
    for (long long i = 0; i < shown; i++) {
        potential += rows[i].over;
        if (i < 3) {
            out_addf(out, "REC %lld %s %lld %lld", i + 1, rows[i].category,
                     rows[i].over, rows[i].limit);
        }
    }
    out_addf(out, "POTENTIAL %lld", potential);
    free(rows);
}
