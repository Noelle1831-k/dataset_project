#include "app.h"

typedef struct {
    long long metric;
    char id[ID_LIMIT + 1];
} RankRow;

long long metric_of(const Leg *leg, const char *key) {
    if (strcmp(key, "cost") == 0) {
        return leg->cost;
    }
    if (strcmp(key, "dist") == 0) {
        return leg->dist;
    }
    if (strcmp(key, "dur") == 0) {
        return leg->end - leg->start;
    }
    return value_of(leg);
}

static int row_before(const RankRow *a, const RankRow *b) {
    if (a->metric != b->metric) {
        return a->metric > b->metric;
    }
    return strcmp(a->id, b->id) < 0;
}

int rank_routes(Store *st, int k, const char *key) {
    RankRow rows[MAX_ROUTES];
    int count = 0;
    int i = 0;
    int j = 0;
    int shown = 0;
    for (i = 0; i < st->count; i += 1) {
        memset(&rows[count], 0, sizeof(rows[count]));
        rows[count].metric = metric_of(&st->routes[i], key);
        copy_text(rows[count].id, sizeof(rows[count].id), st->routes[i].id);
        count += 1;
    }
    for (i = 1; i < count; i += 1) {
        RankRow swap = rows[i];
        j = i - 1;
        while (j >= 0 && row_before(&swap, &rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = swap;
    }
    shown = (count > k) ? k : count;
    printf("RANK %d\n", shown);
    for (i = 0; i < shown; i += 1) {
        printf("R %d %s %lld\n", i + 1, rows[i].id, rows[i].metric);
    }
    printf("END\n");
    return 1;
}

static int cmp_end(const Leg *a, const Leg *b) {
    if (a->end != b->end) {
        return a->end < b->end ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int cmp_start(const Leg *a, const Leg *b) {
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int better(const long long *cand, const long long *base) {
    if (cand[0] != base[0]) {
        return cand[0] > base[0];
    }
    if (cand[1] != base[1]) {
        return cand[1] < base[1];
    }
    if (cand[2] != base[2]) {
        return cand[2] < base[2];
    }
    return cand[3] < base[3];
}

int plan_trip(Store *st, int win_start, int win_end) {
    Leg cands[MAX_ROUTES];
    Leg chosen[MAX_ROUTES];
    int prev[MAX_ROUTES];
    int take[MAX_ROUTES + 1];
    long long val[MAX_ROUTES + 1];
    long long cost[MAX_ROUTES + 1];
    long long cnt[MAX_ROUTES + 1];
    long long seqsum[MAX_ROUTES + 1];
    long long dist[MAX_ROUTES + 1];
    int n = 0;
    int chosen_n = 0;
    int i = 0;
    int j = 0;
    int cursor = 0;
    for (i = 0; i < st->count; i += 1) {
        Leg *leg = &st->routes[i];
        if (leg->start >= win_start && leg->end <= win_end) {
            cands[n] = *leg;
            n += 1;
        }
    }
    for (i = 1; i < n; i += 1) {
        Leg swap = cands[i];
        j = i - 1;
        while (j >= 0 && cmp_end(&cands[j], &swap) > 0) {
            cands[j + 1] = cands[j];
            j -= 1;
        }
        cands[j + 1] = swap;
    }
    for (i = 0; i < n; i += 1) {
        int ptr = 0;
        j = i - 1;
        while (j >= 0) {
            if (cands[j].end <= cands[i].start) {
                ptr = j + 1;
                break;
            }
            j -= 1;
        }
        prev[i] = ptr;
    }
    for (i = 0; i <= n; i += 1) {
        val[i] = 0;
        cost[i] = 0;
        cnt[i] = 0;
        seqsum[i] = 0;
        dist[i] = 0;
        take[i] = 0;
    }
    for (i = 1; i <= n; i += 1) {
        Leg *leg = &cands[i - 1];
        int anchor = prev[i - 1];
        long long cand[4];
        long long base[4];
        cand[0] = val[anchor] + value_of(leg);
        cand[1] = cost[anchor] + leg->cost;
        cand[2] = cnt[anchor] + 1;
        cand[3] = seqsum[anchor] + leg->seq;
        base[0] = val[i - 1];
        base[1] = cost[i - 1];
        base[2] = cnt[i - 1];
        base[3] = seqsum[i - 1];
        if (better(cand, base)) {
            val[i] = cand[0];
            cost[i] = cand[1];
            cnt[i] = cand[2];
            seqsum[i] = cand[3];
            dist[i] = dist[anchor] + leg->dist;
            take[i] = 1;
        } else {
            val[i] = base[0];
            cost[i] = base[1];
            cnt[i] = base[2];
            seqsum[i] = base[3];
            dist[i] = dist[i - 1];
            take[i] = 0;
        }
    }
    cursor = n;
    while (cursor > 0) {
        if (take[cursor]) {
            chosen[chosen_n] = cands[cursor - 1];
            chosen_n += 1;
            cursor = prev[cursor - 1];
        } else {
            cursor -= 1;
        }
    }
    for (i = 1; i < chosen_n; i += 1) {
        Leg swap = chosen[i];
        j = i - 1;
        while (j >= 0 && cmp_start(&chosen[j], &swap) > 0) {
            chosen[j + 1] = chosen[j];
            j -= 1;
        }
        chosen[j + 1] = swap;
    }
    printf("PLAN %lld %lld %lld %lld\n", val[n], cost[n], cnt[n], dist[n]);
    for (i = 0; i < chosen_n; i += 1) {
        printf("P %s\n", chosen[i].id);
    }
    printf("END\n");
    return 1;
}
