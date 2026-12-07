#include "common.h"

static int cmp_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_median(const int64_t *values, int n) {
    int64_t copy[MAX_RUNNERS];
    if (n <= 0) {
        return 0;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)n);
    qsort(copy, (size_t)n, sizeof(int64_t), cmp_value);
    if (n % 2 == 1) {
        return copy[n / 2];
    }
    return (copy[n / 2 - 1] + copy[n / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, int n, int pct) {
    int64_t copy[MAX_RUNNERS];
    int index;
    if (n <= 0) {
        return 0;
    }
    memcpy(copy, values, sizeof(int64_t) * (size_t)n);
    qsort(copy, (size_t)n, sizeof(int64_t), cmp_value);
    index = (pct * (n - 1)) / 100;
    if (index < 0) {
        index = 0;
    }
    if (index >= n) {
        index = n - 1;
    }
    return copy[index];
}

Summary met_summarize(const Registry *reg) {
    Summary summary;
    int64_t distances[MAX_RUNNERS];
    memset(&summary, 0, sizeof(summary));
    summary.total = reg->count;
    for (int index = 0; index < reg->count; ++index) {
        const Runner *runner = &reg->items[index];
        distances[index] = runner->distance;
        if (strcmp(runner->status, "ACTIVE") == 0) {
            summary.active += 1;
        } else if (strcmp(runner->status, "DOWNED") == 0) {
            summary.downed += 1;
        } else {
            summary.extracted += 1;
        }
        summary.distance_total += runner->distance;
        summary.kills_total += runner->kills;
        summary.supplies_total += runner->supplies;
        summary.score_total += runner->score;
        if (runner->score > summary.best_score) {
            summary.best_score = runner->score;
        }
    }
    summary.distance_avg = summary.total > 0 ? summary.distance_total / summary.total : 0;
    summary.distance_median = met_median(distances, (int)summary.total);
    summary.distance_p90 = met_percentile(distances, (int)summary.total, 90);
    return summary;
}

void met_render_report(const Summary *summary, const HitList *board, char *out, size_t cap) {
    size_t used = 0;
    int written;
    if (cap == 0) {
        return;
    }
    written = snprintf(out, cap,
        "REPORT total=%" PRId64 " active=%" PRId64 " downed=%" PRId64
        " extracted=%" PRId64 "\nSTATS distance_total=%" PRId64
        " distance_avg=%" PRId64 " distance_median=%" PRId64
        " distance_p90=%" PRId64 " kills_total=%" PRId64
        " supplies_total=%" PRId64 " score_total=%" PRId64
        " best_score=%" PRId64,
        summary->total, summary->active, summary->downed, summary->extracted,
        summary->distance_total, summary->distance_avg, summary->distance_median,
        summary->distance_p90, summary->kills_total, summary->supplies_total,
        summary->score_total, summary->best_score);
    if (written < 0) {
        out[0] = '\0';
        return;
    }
    used = (size_t)written;
    for (int index = 0; index < board->count && used + 1 < cap; ++index) {
        const Runner *runner = board->hits[index];
        written = snprintf(out + used, cap - used,
            "\nLEADERBOARD rank=%d runner=%s score=%" PRId64 " dist=%" PRId64
            " kills=%" PRId64, index + 1, runner->rid, runner->score,
            runner->distance, runner->kills);
        if (written < 0) {
            return;
        }
        used += (size_t)written;
    }
}

void met_render_filter(const HitList *hits, char *out, size_t cap) {
    size_t used = 0;
    int written;
    if (cap == 0) {
        return;
    }
    out[0] = '\0';
    for (int index = 0; index < hits->count && used + 1 < cap; ++index) {
        const Runner *runner = hits->hits[index];
        written = snprintf(out + used, cap - used,
            "%sFILTER runner=%s class=%s status=%s dist=%" PRId64 " score=%" PRId64,
            index == 0 ? "" : "\n", runner->rid, runner->archetype, runner->status,
            runner->distance, runner->score);
        if (written < 0) {
            return;
        }
        used += (size_t)written;
    }
    if (used + 1 < cap) {
        written = snprintf(out + used, cap - used, "%sTOTAL matches=%d",
                           hits->count == 0 ? "" : "\n", hits->count);
        if (written > 0) {
            used += (size_t)written;
        }
    }
}

void met_render_inspect(const Runner *runner, char *out, size_t cap) {
    const char *alert = runner->health <= 25 ? "LOW" : "OK";
    snprintf(out, cap,
        "INSPECT runner=%s class=%s status=%s pace=%" PRId64 " health=%" PRId64
        " stamina=%" PRId64 " supplies=%" PRId64 " dist=%" PRId64
        " kills=%" PRId64 " score=%" PRId64 " alert=%s",
        runner->rid, runner->archetype, runner->status, runner->pace,
        runner->health, runner->stamina, runner->supplies, runner->distance,
        runner->kills, runner->score, alert);
}
