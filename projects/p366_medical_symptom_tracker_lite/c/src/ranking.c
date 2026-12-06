#include "app.h"

int risk_score(const Entry *item) {
    int base = item->severity * RISK_SCALE;
    int extra = (item->duration * RISK_SCALE) / RISK_DEN;
    return base + extra;
}

int rank_less(const Entry *left, const Entry *right) {
    int left_risk = risk_score(left);
    int right_risk = risk_score(right);
    if (left_risk != right_risk) {
        return left_risk > right_risk;
    }
    if (left->severity != right->severity) {
        return left->severity > right->severity;
    }
    if (left->duration != right->duration) {
        return left->duration > right->duration;
    }
    return left->id < right->id;
}

static void sort_ranked(Entry *rows, int count) {
    int i = 1;
    while (i < count) {
        Entry key = rows[i];
        int j = i - 1;
        while (j >= 0 && rank_less(&key, &rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
        i += 1;
    }
}

void handle_rank(App *app, char *tok[]) {
    int k = 0;
    Entry rows[MAX_ENTRIES];
    int count = app->count;
    int limit = 0;
    int i = 0;
    if (!parse_range(tok[1], 1, 100, &k)) {
        printf("ERR BAD_K\n");
        return;
    }
    while (i < count) {
        rows[i] = app->records[i];
        i += 1;
    }
    sort_ranked(rows, count);
    limit = k;
    if (limit > count) {
        limit = count;
    }
    i = 0;
    while (i < limit) {
        printf("K %d %d\n", rows[i].id, risk_score(&rows[i]));
        i += 1;
    }
    printf("END %d\n", limit);
}
