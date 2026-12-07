#include "app.h"

#include <math.h>

long long integer_sqrt(long long value) {
    if (value <= 0) {
        return 0;
    }
    long long root = (long long)sqrt((double)value);
    while (root > 0 && root * root > value) {
        root -= 1;
    }
    while ((root + 1) * (root + 1) <= value) {
        root += 1;
    }
    return root;
}

int collect_counts(const Dataset *dataset, char (*names)[TOKEN_LEN + 1], int *counts) {
    int kinds = 0;
    for (int index = 0; index < dataset->total; index += 1) {
        int found = -1;
        for (int slot = 0; slot < kinds; slot += 1) {
            if (strcmp(names[slot], dataset->tokens[index]) == 0) {
                found = slot;
                break;
            }
        }
        if (found >= 0) {
            counts[found] += 1;
        } else {
            strcpy(names[kinds], dataset->tokens[index]);
            counts[kinds] = 1;
            kinds += 1;
        }
    }
    return kinds;
}

int sim_score(const Dataset *left, const Dataset *right, const char *metric) {
    char left_names[MAX_TOKENS][TOKEN_LEN + 1];
    char right_names[MAX_TOKENS][TOKEN_LEN + 1];
    int left_counts[MAX_TOKENS];
    int right_counts[MAX_TOKENS];
    int left_kinds = collect_counts(left, left_names, left_counts);
    int right_kinds = collect_counts(right, right_names, right_counts);
    long long inter = 0;
    long long dot = 0;
    long long left_norm = 0;
    long long right_norm = 0;
    for (int index = 0; index < left_kinds; index += 1) {
        long long count = (long long)left_counts[index];
        left_norm += count * count;
        for (int slot = 0; slot < right_kinds; slot += 1) {
            if (strcmp(left_names[index], right_names[slot]) == 0) {
                inter += 1;
                dot += count * (long long)right_counts[slot];
                break;
            }
        }
    }
    for (int slot = 0; slot < right_kinds; slot += 1) {
        long long count = (long long)right_counts[slot];
        right_norm += count * count;
    }
    if (strcmp(metric, "jaccard") == 0) {
        long long union_size = (long long)left_kinds + (long long)right_kinds - inter;
        if (union_size == 0) {
            return 0;
        }
        return (int)((10000LL * inter) / union_size);
    }
    if (strcmp(metric, "dice") == 0) {
        long long total = (long long)left_kinds + (long long)right_kinds;
        if (total == 0) {
            return 0;
        }
        return (int)((20000LL * inter) / total);
    }
    if (strcmp(metric, "cosine") == 0) {
        if (left_norm == 0 || right_norm == 0 || dot == 0) {
            return 0;
        }
        long long numerator = 10000LL * dot;
        long long squared = (numerator * numerator) / (left_norm * right_norm);
        return (int)integer_sqrt(squared);
    }
    return 0;
}

void cmd_sim(Store *store, char (*args)[WORD_LEN + 1], int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_valid_id(args[0]) || !is_valid_id(args[1])) {
        printf("ERR ARG\n");
        return;
    }
    const char *metric = parse_metric(args[2]);
    if (metric == NULL) {
        printf("ERR ARG\n");
        return;
    }
    Dataset *left = store_get(store, args[0]);
    Dataset *right = store_get(store, args[1]);
    if (left == NULL || right == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    printf("SIM %s %s %s %d\n", metric, args[0], args[1], sim_score(left, right, metric));
}

static void sort_sizes(int *sizes, int count) {
    for (int index = 1; index < count; index += 1) {
        int key = sizes[index];
        int slot = index - 1;
        while (slot >= 0 && sizes[slot] > key) {
            sizes[slot + 1] = sizes[slot];
            slot -= 1;
        }
        sizes[slot + 1] = key;
    }
}

void cmd_stats(Store *store) {
    Dataset *sorted[MAX_DATASETS];
    int count = store_collect_sorted(store, sorted);
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    static char global[MAX_GLOBAL][TOKEN_LEN + 1];
    int sizes[MAX_DATASETS];
    int unique_global = 0;
    long long token_total = 0;
    int empty = 0;
    for (int index = 0; index < count; index += 1) {
        Dataset *dataset = sorted[index];
        sizes[index] = dataset->total;
        token_total += dataset->total;
        if (dataset->total == 0) {
            empty += 1;
        }
        for (int slot = 0; slot < dataset->total; slot += 1) {
            int seen = 0;
            for (int known = 0; known < unique_global; known += 1) {
                if (strcmp(global[known], dataset->tokens[slot]) == 0) {
                    seen = 1;
                    break;
                }
            }
            if (!seen) {
                strcpy(global[unique_global], dataset->tokens[slot]);
                unique_global += 1;
            }
        }
    }
    sort_sizes(sizes, count);
    int middle = sizes[count / 2];
    int mean = (int)(token_total / (long long)count);
    printf("STATS %d %lld %d %d %d %d %d %d\n", count, token_total, unique_global, mean,
           middle, sizes[count - 1], sizes[0], empty);
}
