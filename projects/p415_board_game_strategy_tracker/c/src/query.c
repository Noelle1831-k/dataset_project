#include "app.h"

static Play rows[MAX_PLAYS];

bool query_matches(const Play *play, long long low, long long high,
                   long long max_risk) {
    if (play->points < low) {
        return false;
    }
    if (play->points > high) {
        return false;
    }
    if (play->risk > max_risk) {
        return false;
    }
    return true;
}

static int cmp_by_id(const void *left, const void *right) {
    const Play *a = (const Play *)left;
    const Play *b = (const Play *)right;
    return strcmp(a->id, b->id);
}

void do_query(const Store *st, char fields[][FIELD_MAX], int n) {
    long long low = 0;
    long long high = 0;
    long long max_risk = 0;
    int hits = 0;
    if (n != 4) {
        print_err("SYNTAX");
        return;
    }
    if (!int_arg(fields[1], -MAX_POINTS, MAX_POINTS, &low)) {
        return;
    }
    if (!int_arg(fields[2], -MAX_POINTS, MAX_POINTS, &high)) {
        return;
    }
    if (!int_arg(fields[3], 0, MAX_RISK, &max_risk)) {
        return;
    }
    for (int i = 0; i < st->count; i += 1) {
        if (query_matches(&st->plays[i], low, high, max_risk)) {
            rows[hits] = st->plays[i];
            hits += 1;
        }
    }
    qsort(rows, (size_t)hits, sizeof(Play), cmp_by_id);
    printf("Q %d\n", hits);
    for (int i = 0; i < hits; i += 1) {
        printf("%s %s %lld %lld %lld\n", rows[i].id, rows[i].name,
               rows[i].points, rows[i].risk, rows[i].turn);
    }
}
