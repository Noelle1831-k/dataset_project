#include "common.h"

int srch_rank_less(const Frame *left, const Frame *right) {
    int64_t left_area = dom_area(left);
    int64_t right_area = dom_area(right);
    if (left_area != right_area) {
        return left_area > right_area;
    }
    if (left->border != right->border) {
        return left->border > right->border;
    }
    if (left->zorder != right->zorder) {
        return left->zorder < right->zorder;
    }
    return strcmp(left->photo, right->photo) < 0;
}

int srch_rank(const Frame *frames, int count, int limit, const Frame **out) {
    int written = 0;
    if (limit <= 0 || count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; ++i) {
        const Frame *candidate = &frames[i];
        int pos = written;
        int upper;
        while (pos > 0 && srch_rank_less(candidate, out[pos - 1])) {
            pos -= 1;
        }
        if (pos >= limit) {
            continue;
        }
        upper = written < limit ? written : limit - 1;
        for (int j = upper; j > pos; --j) {
            out[j] = out[j - 1];
        }
        out[pos] = candidate;
        if (written < limit) {
            written += 1;
        }
    }
    return written;
}

int srch_count_bordered(const Frame *frames, int count) {
    int bordered = 0;
    for (int i = 0; i < count; ++i) {
        if (frames[i].border >= 1) {
            bordered += 1;
        }
    }
    return bordered;
}

const Frame *srch_largest(const Frame *frames, int count) {
    const Frame *best;
    if (count <= 0) {
        return NULL;
    }
    best = &frames[0];
    for (int i = 1; i < count; ++i) {
        if (srch_rank_less(&frames[i], best)) {
            best = &frames[i];
        }
    }
    return best;
}
