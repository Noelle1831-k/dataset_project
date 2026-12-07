#include "common.h"

static int cmp_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : (left > right ? 1 : 0);
}

static int64_t lower_median(const int64_t values[], int count) {
    int64_t copy[MAX_TARGETS];
    int i;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) copy[i] = values[i];
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    return copy[(count - 1) / 2];
}

static int64_t nearest_p90(const int64_t values[], int count) {
    int64_t copy[MAX_TARGETS];
    int i, rank;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) copy[i] = values[i];
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    rank = (9 * count + 9) / 10;
    return copy[rank - 1];
}

static const Target *top_by(const Registry *reg, int use_threat) {
    const Target *best = NULL;
    int i;
    for (i = 0; i < reg->count; ++i) {
        const Target *target = &reg->items[i];
        if (best == NULL || (use_threat && (target->threat > best->threat ||
            (target->threat == best->threat && strcmp(target->id, best->id) < 0))) ||
            (!use_threat && (target->bounty > best->bounty ||
            (target->bounty == best->bounty && strcmp(target->id, best->id) < 0))) ) best = target;
    }
    return best;
}

int met_report(const Registry *reg, int journal_depth, Lines *out, Err *err) {
    int64_t threats[MAX_TARGETS], bounties[MAX_TARGETS], sum_threat = 0, sum_bounty = 0;
    int active = 0, neutralized = 0, evaded = 0, outliers = 0, i;
    int64_t avg_threat = 0, avg_bounty = 0;
    const Target *threat_top;
    const Target *bounty_top;
    char top_threat[32] = "-", top_bounty[32] = "-", line[512];
    (void)err;
    for (i = 0; i < reg->count; ++i) {
        const Target *target = &reg->items[i];
        threats[i] = target->threat;
        bounties[i] = target->bounty;
        sum_threat += target->threat;
        sum_bounty += target->bounty;
        if (strcmp(target->status, "ACTIVE") == 0) active += 1;
        else if (strcmp(target->status, "NEUTRALIZED") == 0) neutralized += 1;
        else if (strcmp(target->status, "EVADED") == 0) evaded += 1;
        if (target->threat >= 800) outliers += 1;
    }
    if (reg->count > 0) {
        avg_threat = sum_threat / reg->count;
        avg_bounty = sum_bounty / reg->count;
    }
    threat_top = top_by(reg, 1);
    bounty_top = top_by(reg, 0);
    if (threat_top != NULL) snprintf(top_threat, sizeof(top_threat), "%s:%lld", threat_top->id, (long long)threat_top->threat);
    if (bounty_top != NULL) snprintf(top_bounty, sizeof(top_bounty), "%s:%lld", bounty_top->id, (long long)bounty_top->bounty);
    snprintf(line, sizeof(line),
        "REPORT total=%d active=%d neutralized=%d evaded=%d avg_threat=%lld median_threat=%lld "
        "p90_threat=%lld avg_bounty=%lld outliers=%d top_threat=%s top_bounty=%s journal=%d",
        reg->count, active, neutralized, evaded, (long long)avg_threat,
        (long long)lower_median(threats, reg->count), (long long)nearest_p90(threats, reg->count),
        (long long)avg_bounty, outliers, top_threat, top_bounty, journal_depth);
    lines_push(out, line);
    return ST_OK;
}
