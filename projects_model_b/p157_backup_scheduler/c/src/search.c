#include "common.h"

bool srch_match(const Job *job, const Bounds *bounds) {
    if (bounds->has_freq && strcmp(job->freq, bounds->freq) != 0) {
        return false;
    }
    if (bounds->has_dest && strcmp(job->dest, bounds->dest) != 0) {
        return false;
    }
    if (bounds->has_status && strcmp(job->status, bounds->status) != 0) {
        return false;
    }
    if (bounds->has_min && job->size < bounds->min_size) {
        return false;
    }
    if (bounds->has_max && job->size > bounds->max_size) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *reg, const Bounds *bounds, Job *out, int cap) {
    int used = 0;
    for (int index = 0; index < reg->count && used < cap; index++) {
        if (srch_match(&reg->jobs[index], bounds)) {
            out[used] = reg->jobs[index];
            used++;
        }
    }
    return used;
}

bool srch_rank_before(const Job *left, const Job *right) {
    int64_t a = dom_score(left);
    int64_t b = dom_score(right);
    if (a != b) {
        return a > b;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return strcmp(left->id, right->id) < 0;
}

static int rank_cmp(const void *raw_left, const void *raw_right) {
    const Job *left = (const Job *)raw_left;
    const Job *right = (const Job *)raw_right;
    if (srch_rank_before(left, right)) {
        return -1;
    }
    if (srch_rank_before(right, left)) {
        return 1;
    }
    return 0;
}

int srch_leaderboard(const Registry *reg, int64_t top, Job *out, int cap) {
    int used = 0;
    for (int index = 0; index < reg->count && used < cap; index++) {
        out[used] = reg->jobs[index];
        used++;
    }
    qsort(out, (size_t)used, sizeof(Job), rank_cmp);
    if (top < (int64_t)used) {
        used = (int)top;
    }
    return used;
}
