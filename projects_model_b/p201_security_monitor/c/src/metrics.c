#include "common.h"

static int met_compare_int(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_median(const int64_t *sorted, int count) {
    if (count <= 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return sorted[middle];
    }
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

int64_t met_percentile(const int64_t *sorted, int count, int rank_percent) {
    if (count <= 0) {
        return 0;
    }
    int64_t rank = ((int64_t)rank_percent * count + 99) / 100;
    int index = (int)(rank - 1);
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    return sorted[index];
}

void met_stats(const Flow *flows, int count, Stats *stats) {
    memset(stats, 0, sizeof *stats);
    stats->flows = count;
    if (count <= 0) {
        return;
    }
    int64_t *values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) {
        return;
    }
    for (int index = 0; index < count; index++) {
        const Flow *flow = &flows[index];
        values[index] = flow->bytes;
        stats->bytes_total += flow->bytes;
        stats->alerts += flow->alert;
        stats->severity[flow->severity] += 1;
        if (strcmp(flow->proto, "icmp") == 0) {
            stats->protos[0] += 1;
        } else if (strcmp(flow->proto, "tcp") == 0) {
            stats->protos[1] += 1;
        } else {
            stats->protos[2] += 1;
        }
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_int);
    stats->bytes_mean = stats->bytes_total / count;
    stats->bytes_median = met_median(values, count);
    stats->bytes_p95 = met_percentile(values, count, 95);
    free(values);
}

void met_render_flow(const Flow *flow, char *out, size_t cap) {
    snprintf(out, cap, "FLOW id=%s src=%s dst=%s proto=%s bytes=%" PRId64 " port=%" PRId64
             " score=%" PRId64 " severity=%s", flow->id, flow->src, flow->dst, flow->proto,
             flow->bytes, flow->port, flow->score, dom_severity_name(flow->severity));
}

void met_render_rank(int position, const Flow *flow, char *out, size_t cap) {
    snprintf(out, cap, "RANK pos=%d id=%s score=%" PRId64 " severity=%s", position, flow->id,
             flow->score, dom_severity_name(flow->severity));
}

void met_render_report(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap, "REPORT flows=%d alerts=%d bytes_total=%" PRId64 " bytes_mean=%" PRId64
             " bytes_median=%" PRId64 " bytes_p95=%" PRId64
             " severity=CRITICAL:%" PRId64 ",HIGH:%" PRId64 ",MEDIUM:%" PRId64 ",LOW:%" PRId64
             " protos=icmp:%" PRId64 ",tcp:%" PRId64 ",udp:%" PRId64,
             stats->flows, stats->alerts, stats->bytes_total, stats->bytes_mean, stats->bytes_median,
             stats->bytes_p95, stats->severity[0], stats->severity[1], stats->severity[2],
             stats->severity[3], stats->protos[0], stats->protos[1], stats->protos[2]);
}
