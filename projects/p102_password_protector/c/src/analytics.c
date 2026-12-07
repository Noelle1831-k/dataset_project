#include "app.h"

static int compare_int(const void *left, const void *right) {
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

int median_score(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void stats_report(Vault *vault, char *out, size_t cap) {
    int total = vault_count(vault);
    if (total == 0) {
        snprintf(out, cap, "STATS 0 0 0 0 0 0 0 0");
        return;
    }
    int *scores = (int *)malloc((size_t)total * sizeof(int));
    if (scores == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int score_sum = 0;
    int weak = 0;
    int i;
    for (i = 0; i < total; i += 1) {
        scores[i] = vault->items[i].score;
        score_sum += scores[i];
        if (scores[i] < 50) {
            weak += 1;
        }
    }
    int median = median_score(scores, total);
    int maximum = scores[total - 1];
    int minimum = scores[0];
    int reused = 0;
    int unique = 0;
    for (i = 0; i < total; i += 1) {
        int64_t target = vault->items[i].fingerprint;
        bool seen_before = false;
        int j;
        for (j = 0; j < i; j += 1) {
            if (vault->items[j].fingerprint == target) {
                seen_before = true;
                break;
            }
        }
        if (seen_before) {
            continue;
        }
        int frequency = 0;
        for (j = 0; j < total; j += 1) {
            if (vault->items[j].fingerprint == target) {
                frequency += 1;
            }
        }
        unique += 1;
        if (frequency > 1) {
            reused += frequency;
        }
    }
    int average = score_sum / total;
    snprintf(out, cap, "STATS %d %d %d %d %d %d %d %d",
             total, average, median, maximum, minimum, weak, reused, unique);
    free(scores);
}
