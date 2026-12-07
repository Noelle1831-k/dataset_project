#include "app.h"

static long long sorted_points[MAX_PLAYS];

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

long long median_of(long long *points, int n) {
    long long mid = (long long)(n / 2);
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return points[mid];
    }
    return trunc_div(points[mid - 1] + points[mid], 2);
}

const char *grade_of(long long eval, long long count) {
    if (count == 0) {
        return "N";
    }
    if (eval >= 500) {
        return "S";
    }
    if (eval >= 300) {
        return "A";
    }
    if (eval >= 100) {
        return "B";
    }
    if (eval >= 0) {
        return "C";
    }
    return "D";
}

static int cmp_ll(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void aggregate(const Store *st, Agg *agg) {
    bool first = true;
    const char *grade = NULL;
    agg->count = (long long)st->count;
    agg->sum = 0;
    agg->risk = 0;
    agg->low = 0;
    agg->high = 0;
    for (int i = 0; i < st->count; i += 1) {
        long long value = st->plays[i].points;
        sorted_points[i] = value;
        agg->sum += value;
        agg->risk += st->plays[i].risk;
        if (first) {
            agg->low = value;
            agg->high = value;
            first = false;
            continue;
        }
        if (value < agg->low) {
            agg->low = value;
        }
        if (value > agg->high) {
            agg->high = value;
        }
    }
    qsort(sorted_points, (size_t)st->count, sizeof(long long), cmp_ll);
    agg->mean = agg->count > 0 ? trunc_div(agg->sum, agg->count) : 0;
    agg->median = median_of(sorted_points, st->count);
    agg->eval = agg->sum * 5 - agg->risk * 2 + agg->count * 10;
    grade = grade_of(agg->eval, agg->count);
    agg->grade[0] = grade[0];
    agg->grade[1] = '\0';
}

void do_stats(const Store *st) {
    Agg agg;
    aggregate(st, &agg);
    printf("ST %lld %lld %lld %lld %lld %lld %lld %lld %s\n",
           agg.count, agg.sum, agg.mean, agg.median, agg.low, agg.high,
           agg.risk, agg.eval, agg.grade);
    printf("CFG %s %lld %lld %lld %d\n", st->name, st->target,
           st->max_turns, st->turn_seq, store_free_slots(st));
}
