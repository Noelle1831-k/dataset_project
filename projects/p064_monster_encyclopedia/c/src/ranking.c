#include "app.h"

int rank_less(const Monster *left, const Monster *right, const char *mode) {
    if (strcmp(mode, "threat") == 0) {
        int left_score = threat_score(left);
        int right_score = threat_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->mid < right->mid;
    }
    if (strcmp(mode, "reward") == 0) {
        if (left->reward != right->reward) {
            return left->reward > right->reward;
        }
        return left->mid < right->mid;
    }
    if (strcmp(mode, "tier") == 0) {
        if (left->tier != right->tier) {
            return left->tier > right->tier;
        }
        if (left->reward != right->reward) {
            return left->reward > right->reward;
        }
        return left->mid < right->mid;
    }
    if (strcmp(mode, "name") == 0) {
        int cmp = strcmp(left->name, right->name);
        if (cmp != 0) {
            return cmp < 0;
        }
        return left->mid < right->mid;
    }
    return left->mid < right->mid;
}

int rank_order(Monster **rows, int count, const char *mode, Monster **out) {
    for (int index = 0; index < count; index += 1) {
        out[index] = rows[index];
    }
    for (int index = 1; index < count; index += 1) {
        Monster *key = out[index];
        int pos = index - 1;
        while (pos >= 0 && rank_less(key, out[pos], mode) != 0) {
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = key;
    }
    return count;
}

int rank_top(Monster **rows, int count, const char *mode, int limit, Monster **out) {
    int ordered = rank_order(rows, count, mode, out);
    if (limit <= 0 || limit >= ordered) {
        return ordered;
    }
    return limit;
}
