#include "common.h"

static int srch_scan_before(const Registry *reg, int left, int right) {
    const Session *a = &reg->state.sessions[left];
    const Session *b = &reg->state.sessions[right];
    const int64_t score_a = met_score(a);
    const int64_t score_b = met_score(b);
    if (score_a != score_b) {
        return score_a > score_b;
    }
    const int64_t median_a = dom_median(a);
    const int64_t median_b = dom_median(b);
    if (median_a != median_b) {
        return median_a > median_b;
    }
    return strcmp(a->sid, b->sid) < 0;
}

static int srch_rank_before(const Registry *reg, int left, int right) {
    const Session *a = &reg->state.sessions[left];
    const Session *b = &reg->state.sessions[right];
    const int64_t score_a = met_score(a);
    const int64_t score_b = met_score(b);
    if (score_a != score_b) {
        return score_a > score_b;
    }
    if (a->calibration != b->calibration) {
        return a->calibration > b->calibration;
    }
    return strcmp(a->sid, b->sid) < 0;
}

typedef int (*RowCompare)(const Registry *, int, int);

static void srch_sort(const Registry *reg, RowSet *rows, RowCompare before) {
    for (int index = 1; index < rows->count; ++index) {
        const int key = rows->indices[index];
        int slot = index - 1;
        while (slot >= 0 && before(reg, key, rows->indices[slot])) {
            rows->indices[slot + 1] = rows->indices[slot];
            slot -= 1;
        }
        rows->indices[slot + 1] = key;
    }
}

void srch_scan(const Registry *reg, DomId domain, int64_t low, int64_t high,
               RowSet *out) {
    out->count = 0;
    for (int index = 0; index < reg->state.count; ++index) {
        const Session *session = &reg->state.sessions[index];
        if (session->domain != domain) {
            continue;
        }
        const int64_t score = met_score(session);
        if (score < low || score > high) {
            continue;
        }
        if (out->count < MAX_SESSIONS) {
            out->indices[out->count] = index;
            out->count += 1;
        }
    }
    srch_sort(reg, out, srch_scan_before);
}

void srch_rank(const Registry *reg, int64_t limit, RowSet *out) {
    out->count = 0;
    const int64_t capped = limit > RANK_LIMIT ? RANK_LIMIT : limit;
    for (int index = 0; index < reg->state.count; ++index) {
        if (out->count < MAX_SESSIONS) {
            out->indices[out->count] = index;
            out->count += 1;
        }
    }
    srch_sort(reg, out, srch_rank_before);
    if (capped >= 0 && (int64_t)out->count > capped) {
        out->count = (int)capped;
    }
}
