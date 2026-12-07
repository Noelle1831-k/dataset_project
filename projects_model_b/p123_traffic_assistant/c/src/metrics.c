#include "common.h"

#define MET_CONGESTED_FLOW 700LL

int64_t met_lower_median(const int64_t *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int64_t num,
                       int64_t den)
{
    int64_t index;
    if (count <= 0 || den == 0) {
        return 0;
    }
    index = (int64_t)(count - 1) * num / den;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

static int met_cmp_i64(const void *left, const void *right)
{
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

StatusCode met_report(const Registry *reg, char *out, size_t cap)
{
    Segment ordered[REG_MAX_ROWS];
    int64_t qualities[REG_MAX_ROWS];
    int count;
    int i;
    int congested = 0;
    int64_t total_length = 0;
    int64_t quality_sum = 0;
    int64_t flow_sum = 0;
    int64_t accident_sum = 0;
    int64_t flow_max = 0;
    int64_t flow_min = 0;
    size_t used = 0;

    count = reg_ordered(reg, ordered, REG_MAX_ROWS);
    if (count <= 0) {
        return ST_EMPTY;
    }
    for (i = 0; i < count; i++) {
        const Segment *seg = &ordered[i];
        qualities[i] = seg->quality;
        if (seg->flow >= MET_CONGESTED_FLOW || dom_congested(seg)) {
            congested += 1;
        }
        total_length += seg->length;
        quality_sum += seg->quality * 100;
        flow_sum += seg->flow;
        accident_sum += seg->accidents;
        if (i == 0 || seg->flow > flow_max) {
            flow_max = seg->flow;
        }
        if (i == 0 || seg->flow < flow_min) {
            flow_min = seg->flow;
        }
    }
    qsort(qualities, (size_t)count, sizeof(int64_t), met_cmp_i64);
    used += (size_t)snprintf(out + used, cap - used,
                             "REPORT count=%d congested=%d total_length=%" PRId64
                             " rev=%" PRId64 "\n",
                             count, congested, total_length, reg->rev);
    used += (size_t)snprintf(out + used, cap - used,
                             "QUALITY mean_bp=%" PRId64 " median=%" PRId64
                             " p90=%" PRId64 " spread=%" PRId64 "\n",
                             quality_sum / count,
                             met_lower_median(qualities, count),
                             met_percentile(qualities, count, 9, 10),
                             qualities[count - 1] - qualities[0]);
    snprintf(out + used, cap - used,
             "FLOW mean=%" PRId64 " max=%" PRId64 " min=%" PRId64
             " accidents=%" PRId64,
             flow_sum / count, flow_max, flow_min, accident_sum);
    return ST_OK;
}
