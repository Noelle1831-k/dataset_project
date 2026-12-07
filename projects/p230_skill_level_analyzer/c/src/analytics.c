#include "app.h"

int difficulty(const Skill *skill) {
    int weighted = skill->attr * 3 + skill->complexity * 5 + skill->progression * 2;
    return weighted / 10;
}

int tier_index(int score) {
    if (score >= 80) {
        return 4;
    } else if (score >= 60) {
        return 3;
    } else if (score >= 40) {
        return 2;
    } else if (score >= 20) {
        return 1;
    }
    return 0;
}

const char *tier_for(int score) {
    return tier_name(tier_index(score));
}

static int compare_score(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

void statistics(const Store *store, Stats *out) {
    memset(out, 0, sizeof(Stats));
    int count = store_size(store);
    out->count = count;
    if (count == 0) {
        return;
    }
    int scores[MAX_SKILLS];
    int total = 0;
    int minimum = 101;
    int maximum = 0;
    for (int index = 0; index < count; index++) {
        int score = difficulty(&store->items[index]);
        scores[index] = score;
        total += score;
        if (score < minimum) {
            minimum = score;
        }
        if (score > maximum) {
            maximum = score;
        }
        out->tiers[tier_index(score)] += 1;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_score);
    int middle = count / 2;
    if (count % 2 == 1) {
        out->median = scores[middle];
    } else {
        out->median = (scores[middle - 1] + scores[middle]) / 2;
    }
    out->average = total / count;
    out->minimum = minimum;
    out->maximum = maximum;
}
