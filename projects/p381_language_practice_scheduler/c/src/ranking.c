#include "app.h"

int rank_score(const Session *session) {
    if (session->minutes <= 0) {
        return 0;
    }
    return (session->logged * 10000) / session->minutes;
}

static int compare_score(const void *left, const void *right) {
    const Session *a = (const Session *)left;
    const Session *b = (const Session *)right;
    int sa = rank_score(a);
    int sb = rank_score(b);
    if (sa != sb) {
        return sa < sb ? 1 : -1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? 1 : -1;
    }
    return strcmp(a->sid, b->sid);
}

int rank_order_score(const Store *store, Session *out) {
    int count = store_ordered(store, out);
    qsort(out, (size_t)count, sizeof(Session), compare_score);
    return count;
}

void run_rank(const Store *store, int top_k, Out *out) {
    Session ranked[MAX_SESSIONS];
    int count = rank_order_score(store, ranked);
    int limit = top_k < count ? top_k : count;
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "RANK %d", limit);
    out_add(out, buffer);
    for (int i = 0; i < limit; ++i) {
        snprintf(buffer, sizeof(buffer), "R %d %s %d", i + 1, ranked[i].sid, rank_score(&ranked[i]));
        out_add(out, buffer);
    }
}

static int compare_plan(const void *left, const void *right) {
    const Session *a = (const Session *)left;
    const Session *b = (const Session *)right;
    if (a->priority != b->priority) {
        return a->priority < b->priority ? 1 : -1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

int plan_order(const Store *store, Session *out) {
    int count = store_ordered(store, out);
    qsort(out, (size_t)count, sizeof(Session), compare_plan);
    return count;
}

void run_plan(const Store *store, int budget, Out *out) {
    Session ordered[MAX_SESSIONS];
    int count = plan_order(store, ordered);
    int used = 0;
    int picks = 0;
    char buffer[MAX_LINE_LEN];
    for (int i = 0; i < count; ++i) {
        if (ordered[i].minutes > budget - used) {
            continue;
        }
        used += ordered[i].minutes;
        picks += 1;
    }
    snprintf(buffer, sizeof(buffer), "PLAN %d %d", used, picks);
    out_add(out, buffer);
    used = 0;
    for (int i = 0; i < count; ++i) {
        if (ordered[i].minutes > budget - used) {
            continue;
        }
        used += ordered[i].minutes;
        snprintf(buffer, sizeof(buffer), "PICK %s %d", ordered[i].sid, ordered[i].minutes);
        out_add(out, buffer);
    }
}
