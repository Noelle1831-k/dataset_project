#include "app.h"

const char *verdict_for(int score) {
    if (score >= 2500) {
        return "ELITE";
    }
    if (score >= 1600) {
        return "STRONG";
    }
    if (score >= 800) {
        return "BALANCED";
    }
    if (score >= 300) {
        return "WEAK";
    }
    return "FRAGILE";
}

void analytics_eval(Store *store) {
    int count = store->party_size;
    if (count == 0) {
        printf("EVAL score=0 coverage=0/5 balance=0 verdict=EMPTY\n");
        return;
    }
    int seen[5] = {0, 0, 0, 0, 0};
    int total = 0;
    int sum_atk = 0;
    int sum_dfn = 0;
    int sum_util = 0;
    for (int index = 0; index < count; index += 1) {
        ClassItem *item = store_find(store, store->party[index]);
        if (item == NULL) {
            continue;
        }
        total += class_score(item);
        sum_atk += item->atk;
        sum_dfn += item->dfn;
        sum_util += item->util;
        if (strcmp(item->role, "tank") == 0) {
            seen[0] = 1;
        } else if (strcmp(item->role, "healer") == 0) {
            seen[1] = 1;
        } else if (strcmp(item->role, "dps") == 0) {
            seen[2] = 1;
        } else if (strcmp(item->role, "support") == 0) {
            seen[3] = 1;
        } else if (strcmp(item->role, "control") == 0) {
            seen[4] = 1;
        }
    }
    int coverage = 0;
    for (int index = 0; index < 5; index += 1) {
        coverage += seen[index];
    }
    int penalty = 0;
    if (!seen[0]) {
        penalty += 40;
    }
    if (!seen[1]) {
        penalty += 40;
    }
    int mean_atk = sum_atk / count;
    int mean_dfn = sum_dfn / count;
    int mean_util = sum_util / count;
    int max_mean = mean_atk;
    if (mean_dfn > max_mean) {
        max_mean = mean_dfn;
    }
    if (mean_util > max_mean) {
        max_mean = mean_util;
    }
    int min_mean = mean_atk;
    if (mean_dfn < min_mean) {
        min_mean = mean_dfn;
    }
    if (mean_util < min_mean) {
        min_mean = mean_util;
    }
    int balance = 1000 - (max_mean - min_mean) * 5;
    if (balance < 0) {
        balance = 0;
    }
    int score = total + coverage * 50 + balance / 10 - penalty;
    if (score < 0) {
        score = 0;
    }
    printf("EVAL score=%d coverage=%d/5 balance=%d verdict=%s\n",
           score, coverage, balance, verdict_for(score));
}

static int int_compare(const void *left, const void *right) {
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

void analytics_stats(Store *store) {
    int count = store->class_count;
    if (count == 0) {
        printf("STATS classes=0 party=%d cap=%d mean_atk=0 mean_def=0 mean_util=0 median_score=0 top_role=NONE\n",
               store->party_size, store->cap);
        return;
    }
    int sum_atk = 0;
    int sum_dfn = 0;
    int sum_util = 0;
    int scores[MAX_CLASSES];
    ClassItem *all[MAX_CLASSES];
    for (int index = 0; index < count; index += 1) {
        ClassItem *item = &store->classes[index];
        sum_atk += item->atk;
        sum_dfn += item->dfn;
        sum_util += item->util;
        scores[index] = class_score(item);
        all[index] = item;
    }
    qsort(scores, (size_t)count, sizeof(int), int_compare);
    int median = scores[(count - 1) / 2];
    const char *ordered[5] = {"control", "dps", "healer", "support", "tank"};
    const char *best_role = "NONE";
    int best_mean = -1;
    for (int index = 0; index < 5; index += 1) {
        ClassItem *selected[MAX_CLASSES];
        int role_count = select_by_role(all, count, ordered[index], selected);
        if (role_count == 0) {
            continue;
        }
        int role_total = 0;
        for (int slot = 0; slot < role_count; slot += 1) {
            role_total += class_score(selected[slot]);
        }
        int mean = role_total / role_count;
        if (mean > best_mean) {
            best_mean = mean;
            best_role = ordered[index];
        }
    }
    printf("STATS classes=%d party=%d cap=%d mean_atk=%d mean_def=%d mean_util=%d median_score=%d top_role=%s\n",
           count, store->party_size, store->cap, sum_atk / count, sum_dfn / count,
           sum_util / count, median, best_role);
}
