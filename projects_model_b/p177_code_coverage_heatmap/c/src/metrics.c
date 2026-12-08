#include "common.h"

static int compare_values(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t median_value(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t p90_value(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int index = (count - 1) * 90 / 100;
    return values[index];
}

void met_summarize(const FileRecord *records, int count, CoverageSummary *summary) {
    int64_t values[REG_CAPACITY];
    memset(summary, 0, sizeof(*summary));
    summary->files = count;
    for (int index = 0; index < count; index++) {
        summary->lines += records[index].total;
        summary->covered += records[index].covered;
        values[index] = records[index].bps;
        if (strcmp(records[index].heat, "CRITICAL") == 0) {
            summary->critical++;
        } else if (strcmp(records[index].heat, "LOW") == 0) {
            summary->low++;
        } else if (strcmp(records[index].heat, "MODERATE") == 0) {
            summary->moderate++;
        } else {
            summary->high++;
        }
    }
    if (summary->lines > 0) {
        summary->coverage_bps = summary->covered * BPS_SCALE / summary->lines;
    }
    if (count > 1) {
        qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    if (count > 0) {
        summary->mean_bps = total / count;
    }
    summary->median_bps = median_value(values, count);
    summary->p90_bps = p90_value(values, count);
}

void met_print_report(FILE *out, const CoverageSummary *summary) {
    fprintf(out,
            "REPORT files=%" PRId64 " lines=%" PRId64 " covered=%" PRId64
            " coverage_bps=%" PRId64 " mean_bps=%" PRId64 " median_bps=%" PRId64
            " p90_bps=%" PRId64 " critical=%" PRId64 " low=%" PRId64
            " moderate=%" PRId64 " high=%" PRId64 "\n",
            summary->files, summary->lines, summary->covered, summary->coverage_bps,
            summary->mean_bps, summary->median_bps, summary->p90_bps, summary->critical,
            summary->low, summary->moderate, summary->high);
}
