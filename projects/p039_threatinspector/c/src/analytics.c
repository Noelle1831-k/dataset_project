#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a - b;
}

int median_of(int *scores, int n) {
    int mid = n / 2;
    if (n % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int mean_of(const int *scores, int n) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        total += scores[i];
    }
    return total / n;
}

static const char *class_name(int idx) {
    if (idx == 0) {
        return "clean";
    }
    if (idx == 1) {
        return "pup";
    }
    if (idx == 2) {
        return "suspicious";
    }
    if (idx == 3) {
        return "malware";
    }
    return "ransomware";
}

static int class_total(const Store *st, const char *name) {
    int count = 0;
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->items[i].cls, name) == 0) {
            count += 1;
        }
    }
    return count;
}

void cmd_stats(const TokenList *tokens, const Store *st) {
    if (!arity(tokens, 1)) {
        emit_error("ARG_COUNT");
        return;
    }
    int *scores = (int *)malloc(sizeof(int) * STORE_CAPACITY);
    if (scores == NULL) {
        emit_error("CAPACITY");
        return;
    }
    int n = 0;
    for (int i = 0; i < st->count; i += 1) {
        scores[n] = st->items[i].score;
        n += 1;
    }
    if (n == 0) {
        printf("STATS count=0 avg=0 median=0 max=0 min=0 quarantined=0\n");
    } else {
        qsort(scores, (size_t)n, sizeof(int), compare_ints);
        int quarantined = 0;
        for (int i = 0; i < st->count; i += 1) {
            if (st->items[i].quarantined) {
                quarantined += 1;
            }
        }
        printf("STATS count=%d avg=%d median=%d max=%d min=%d quarantined=%d\n",
               n, mean_of(scores, n), median_of(scores, n), scores[n - 1],
               scores[0], quarantined);
    }
    printf("CLASS");
    for (int i = 0; i < 5; i += 1) {
        const char *name = class_name(i);
        printf(" %s=%d", name, class_total(st, name));
    }
    printf("\n");
    free(scores);
}
