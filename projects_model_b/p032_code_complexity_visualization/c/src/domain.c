#include "common.h"

static void copy_cap(char *dst, size_t cap, const char *src) {
    if (cap == 0) return;
    strncpy(dst, src, cap - 1);
    dst[cap - 1] = '\0';
}

static int64_t min_i64(int64_t left, int64_t right) {
    return left < right ? left : right;
}

bool dom_valid_id(const char *id) {
    int length;
    if (id == NULL) return false;
    length = (int)strlen(id);
    if (length < 1 || length > 32) return false;
    for (int i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)id[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

int64_t dom_compute_risk(int64_t loc, int64_t cyclo, int64_t depth, int64_t dup) {
    int64_t dup_rate = (dup * 10000) / loc;
    int64_t score = 100;
    score += min_i64(5000, (cyclo - 1) * 320);
    score += min_i64(2500, depth * 360);
    score += min_i64(1500, (dup_rate * 1500) / 10000);
    score += min_i64(1000, (loc / 10) * 40);
    return min_i64(10000, score);
}

const char *dom_grade_for(int64_t risk) {
    if (risk >= 7500) return "CRITICAL";
    if (risk >= 5500) return "HIGH";
    if (risk >= 3000) return "MEDIUM";
    return "LOW";
}

StatusCode dom_build(const char *id, const char *lang, int64_t loc, int64_t cyclo,
                     int64_t depth, int64_t dup, int64_t seq, Snippet *out) {
    memset(out, 0, sizeof(*out));
    copy_cap(out->id, sizeof(out->id), id);
    copy_cap(out->lang, sizeof(out->lang), lang);
    out->loc = loc;
    out->cyclo = cyclo;
    out->depth = depth;
    out->dup = dup;
    out->seq = seq;
    out->risk = dom_compute_risk(loc, cyclo, depth, dup);
    copy_cap(out->grade, sizeof(out->grade), dom_grade_for(out->risk));
    return ST_OK;
}

StatusCode dom_revised(const Snippet *current, const MetricUpdate *changes,
                       Snippet *out) {
    int64_t loc = changes->has_loc ? changes->loc : current->loc;
    int64_t cyclo = changes->has_cyclo ? changes->cyclo : current->cyclo;
    int64_t depth = changes->has_depth ? changes->depth : current->depth;
    int64_t dup = changes->has_dup ? changes->dup : current->dup;
    return dom_build(current->id, current->lang, loc, cyclo, depth, dup,
                     current->seq, out);
}
