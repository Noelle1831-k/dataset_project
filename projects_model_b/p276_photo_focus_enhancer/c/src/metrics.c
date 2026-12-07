#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_evaluate(const Track *track, int64_t base, int64_t intensity, Metrics *out) {
    int count = track->count;
    out->count = count;
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += track->samples[index];
    }
    out->mean = dom_div(total, count);
    int64_t ordered[MAX_SAMPLES];
    memcpy(ordered, track->samples, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) {
        out->median = ordered[count / 2];
    } else {
        out->median = dom_div(ordered[count / 2 - 1] + ordered[count / 2], 2);
    }
    int index90 = ((count - 1) * 90) / 100;
    out->p90 = ordered[index90];
    out->contrast = ordered[count - 1] - ordered[0];
    int64_t energy = 0;
    for (int position = 1; position < count; position++) {
        int64_t delta = track->samples[position] - track->samples[position - 1];
        energy += delta < 0 ? -delta : delta;
    }
    int64_t average_gradient = count > 1 ? energy / (count - 1) : 0;
    out->score = dom_clamp(base + dom_div(average_gradient * intensity, 100), 0, 1000);
}

void met_render_metrics(const char *id, const Metrics *metrics, char *out, size_t capacity) {
    snprintf(out, capacity,
             "OK METRICS id=%s mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " contrast=%" PRId64 " score=%" PRId64 " verdict=%s",
             id, metrics->mean, metrics->median, metrics->p90,
             metrics->contrast, metrics->score, dom_verdict(metrics->score));
}

void met_render_row(const Asset *asset, const Metrics *metrics, char *out, size_t capacity) {
    snprintf(out, capacity,
             "ROW id=%s score=%" PRId64 " mean=%" PRId64 " contrast=%" PRId64
             " verdict=%s",
             asset->id, metrics->score, metrics->mean, metrics->contrast,
             dom_verdict(metrics->score));
}

void met_render_asset(const Asset *asset, int64_t score, const char *verdict,
                      int history, char *out, size_t capacity) {
    snprintf(out, capacity,
             "ASSET id=%s w=%" PRId64 " h=%" PRId64 " base=%" PRId64
             " intensity=%" PRId64 " n=%d score=%" PRId64 " verdict=%s history=%d",
             asset->id, asset->width, asset->height, asset->base,
             asset->intensity, asset->current.count, score, verdict, history);
}
