#include "common.h"

void out_init(Output *out) {
    out->items = NULL;
    out->count = 0;
    out->cap = 0;
}

void out_add(Output *out, const char *text) {
    if (out->count >= out->cap) {
        int next = out->cap > 0 ? out->cap * 2 : 8;
        char **grown = realloc(out->items, sizeof(char *) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        out->items = grown;
        out->cap = next;
    }
    size_t len = strlen(text);
    char *copy = malloc(len + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, text, len + 1);
    out->items[out->count++] = copy;
}

void out_free(Output *out) {
    for (int i = 0; i < out->count; i++) {
        free(out->items[i]);
    }
    free(out->items);
    out->items = NULL;
    out->count = 0;
    out->cap = 0;
}

static int cmp_i64(const void *left, const void *right) {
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

void met_summarise(const int64_t *values, int count, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    if (count <= 0) {
        return;
    }
    int64_t *ordered = malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += ordered[i];
    }
    int index = (9 * count) / 10;
    if (index > count - 1) {
        index = count - 1;
    }
    stats->count = count;
    stats->mean = total / count;
    stats->median = ordered[(count - 1) / 2];
    stats->p90 = ordered[index];
    stats->spread = ordered[count - 1] - ordered[0];
    int64_t limit = 2 * stats->mean;
    for (int i = 0; i < count; i++) {
        if (ordered[i] > limit) {
            stats->outliers++;
        }
    }
    free(ordered);
}

void met_format_asset(const Asset *asset, char *buf, size_t size) {
    snprintf(buf, size,
             "ASSET id=%s host=%s crit=%" PRId64 " open=%d closed=%d risk=%" PRId64
             " posture=%" PRId64 " top=%s",
             asset->id, asset->host, asset->crit, dom_asset_open(asset), dom_asset_closed(asset),
             dom_asset_risk(asset), dom_asset_posture(asset), dom_top_severity(asset));
}

void met_format_finding(const Finding *finding, char *buf, size_t size) {
    snprintf(buf, size,
             "FINDING asset=%s cve=%s sev=%s cvss=%" PRId64 " status=%s risk=%" PRId64,
             finding->asset_id, finding->cve, finding->sev, finding->cvss,
             finding->open ? "open" : "closed", dom_finding_risk(finding));
}

void met_format_stats(const Stats *stats, char *buf, size_t size) {
    snprintf(buf, size,
             "METRICS mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " spread=%" PRId64
             " outliers=%" PRId64,
             stats->mean, stats->median, stats->p90, stats->spread, stats->outliers);
}
