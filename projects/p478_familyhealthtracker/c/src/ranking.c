#include "app.h"

static bool candidate_before(Candidate *left, Candidate *right, bool descending) {
    if (left->value != right->value) {
        if (descending) {
            return left->value > right->value;
        }
        return left->value < right->value;
    }
    return strcmp(left->mid, right->mid) < 0;
}

static void sort_candidates(Candidate *items, int count, bool descending) {
    int i = 1;
    while (i < count) {
        Candidate key = items[i];
        int j = i - 1;
        while (j >= 0 && candidate_before(&key, &items[j], descending)) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

void top_report(Store *st, const char *kind, int limit) {
    Candidate items[MEMBER_LIMIT];
    int total = metric_candidates(st, kind, items, MEMBER_LIMIT);
    bool descending = strcmp(kind, "H") == 0;
    int count = limit < total ? limit : total;
    int i = 0;
    sort_candidates(items, total, descending);
    printf("TOP %s %d\n", kind, count);
    while (i < count) {
        printf("RANK %d %s %d\n", i + 1, items[i].mid, items[i].value);
        i += 1;
    }
}
