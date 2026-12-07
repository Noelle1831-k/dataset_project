#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t first = *(const int64_t *)left;
    const int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

Step dom_advance(int64_t state, int64_t sides) {
    Step step;
    step.state = (state * 48271) % 2147483647;
    step.face = (step.state % sides) + 1;
    return step;
}

bool dom_uniform(const int64_t *values, int n) {
    if (n < 2) {
        return false;
    }
    for (int i = 1; i < n; i++) {
        if (values[i] != values[0]) {
            return false;
        }
    }
    return true;
}

bool dom_straight(const int64_t *values, int n) {
    int64_t sorted[MAX_DICE];
    if (n < 3) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        sorted[i] = values[i];
    }
    qsort(sorted, (size_t)n, sizeof(int64_t), compare_i64);
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            return false;
        }
        if (sorted[i] != sorted[i - 1] + 1) {
            return false;
        }
    }
    return true;
}

int64_t dom_score(const int64_t *values, int n) {
    int64_t total = 0;
    int64_t result = 0;
    int64_t peak = 0;
    for (int i = 0; i < n; i++) {
        total += values[i];
    }
    result = total * 100;
    if (dom_uniform(values, n)) {
        result += 500;
    }
    if (dom_straight(values, n)) {
        result += 300;
    }
    for (int i = 0; i < n; i++) {
        int64_t count = 0;
        for (int j = 0; j < n; j++) {
            if (values[j] == values[i]) {
                count += 1;
            }
        }
        if (count > peak) {
            peak = count;
        }
    }
    if (peak >= 3) {
        result += 200;
    }
    return result;
}

void dom_build_roll(int64_t id, const int64_t *values, int n, Roll *out) {
    memset(out, 0, sizeof(Roll));
    out->id = id;
    out->n = n;
    for (int i = 0; i < n; i++) {
        out->dice[i] = values[i];
        out->sum += values[i];
        if (i == 0 || values[i] < out->minv) {
            out->minv = values[i];
        }
        if (i == 0 || values[i] > out->maxv) {
            out->maxv = values[i];
        }
    }
    for (int i = 0; i < n; i++) {
        bool seen = false;
        for (int j = 0; j < i; j++) {
            if (values[j] == values[i]) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            out->distinct += 1;
        }
    }
    out->straight = dom_straight(values, n) ? 1 : 0;
    out->uniform = dom_uniform(values, n) ? 1 : 0;
    out->score = dom_score(values, n);
}
