#include "common.h"

static const char *report_keys[] = {"mode", "top"};

static int cmp_int64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

StatusCode met_prepare_report(const Parsed *parsed, int *stats_mode, size_t *top) {
    const char *mode = lex_get(parsed, "mode");
    const char *raw = lex_get(parsed, "top");
    int64_t value;
    StatusCode status = lex_require_only(parsed, report_keys, 2);
    if (status != ST_OK) return status;
    *stats_mode = mode != NULL && strcmp(mode, "stats") == 0;
    if (mode != NULL && !*stats_mode && strcmp(mode, "groups") != 0) return ST_BAD_ARG;
    *top = 5;
    if (raw != NULL) {
        status = lex_parse_uint(raw, 1, MAX_TOP, &value);
        if (status != ST_OK) return status;
        *top = (size_t)value;
    }
    return ST_OK;
}

Stats met_compute(const Registry *reg, const Group *groups, int count) {
    Stats stats;
    int64_t sizes[MAX_ACTIVE];
    int i;
    int64_t total = 0;
    memset(&stats, 0, sizeof(stats));
    stats.files = reg->count;
    stats.groups = count;
    for (i = 0; i < reg->count; ++i) { sizes[i] = reg->items[i].size; total += sizes[i]; }
    qsort(sizes, (size_t)reg->count, sizeof(int64_t), cmp_int64);
    if (reg->count > 0) stats.mean = total / reg->count;
    if (reg->count == 1) { stats.median = sizes[0]; stats.p90 = sizes[0]; }
    else if (reg->count > 1 && reg->count % 2 == 1) {
        stats.median = sizes[reg->count / 2];
        stats.p90 = sizes[(reg->count - 1) * 90 / 100];
    } else if (reg->count > 1) {
        stats.median = (sizes[reg->count / 2 - 1] + sizes[reg->count / 2]) / 2;
        stats.p90 = sizes[(reg->count - 1) * 90 / 100];
    }
    for (i = 0; i < reg->count; ++i) if (sizes[i] > stats.mean * 2) ++stats.outliers;
    srch_totals(groups, count, &stats.duplicates, &stats.reclaim);
    if (stats.files > 0) stats.rate = stats.duplicates * 10000 / stats.files;
    return stats;
}

void met_render_groups(const Registry *reg, size_t top) {
    Group groups[MAX_GROUPS];
    FileRecord files[MAX_ACTIVE];
    int count = srch_build_groups(reg, groups);
    int64_t duplicates, reclaim;
    int i, j;
    size_t shown = top < (size_t)count ? top : (size_t)count;
    srch_totals(groups, count, &duplicates, &reclaim);
    printf("REPORT groups=%d duplicates=%" PRId64 " reclaim=%" PRId64 "\n", count, duplicates, reclaim);
    for (i = 0; i < (int)shown; ++i) {
        int n = 0;
        char line[256];
        printf("GROUP size=%" PRId64 " hash=%s count=%" PRId64 " reclaim=%" PRId64 " keep=%s\n",
               groups[i].size, groups[i].hash, groups[i].count, groups[i].reclaim, groups[i].keep);
        for (j = 0; j < reg->count; ++j)
            if (reg->items[j].size == groups[i].size && strcmp(reg->items[j].hash, groups[i].hash) == 0)
                files[n++] = reg->items[j];
        qsort(files, (size_t)n, sizeof(FileRecord), dom_cmp_name);
        for (j = 0; j < n; ++j) {
            dom_format_file(&files[j], false, line, sizeof(line));
            printf("%s\n", line);
        }
    }
}

void met_render_stats(const Registry *reg) {
    Group groups[MAX_GROUPS];
    int count = srch_build_groups(reg, groups);
    Stats stats = met_compute(reg, groups, count);
    printf("STATS files=%" PRId64 " groups=%" PRId64 " duplicates=%" PRId64 " reclaim=%" PRId64 " mean_size=%" PRId64 " median_size=%" PRId64 " p90_size=%" PRId64 " outliers=%" PRId64 " dup_rate_bp=%" PRId64 "\n",
           stats.files, stats.groups, stats.duplicates, stats.reclaim, stats.mean,
           stats.median, stats.p90, stats.outliers, stats.rate);
}

void met_render_filter(const FileRecord *matches, int count, size_t limit) {
    size_t shown = limit < (size_t)count ? limit : (size_t)count;
    size_t i;
    char line[256];
    printf("FILTER matched=%d shown=%d\n", count, (int)shown);
    for (i = 0; i < shown; ++i) {
        dom_format_file(&matches[i], true, line, sizeof(line));
        printf("%s\n", line);
    }
}
