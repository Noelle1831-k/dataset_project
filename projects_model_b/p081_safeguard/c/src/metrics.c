#include "common.h"

static int cmp_risk(const void *left, const void *right) {
    const int64_t *a = (const int64_t *)left;
    const int64_t *b = (const int64_t *)right;
    if (*a < *b) {
        return -1;
    }
    if (*a > *b) {
        return 1;
    }
    return 0;
}

void met_scan_profile(const Device *device, int64_t depth, ScanProfile *out) {
    out->exposure = (device->risk * depth) / 3;
    out->coverage = dom_clamp(100 - depth * 20 - device->threats * 5, 0, 100);
    if (out->exposure >= 5000) {
        memcpy(out->verdict, "FAIL", 5);
    } else if (out->exposure >= 2000) {
        memcpy(out->verdict, "REVIEW", 7);
    } else {
        memcpy(out->verdict, "PASS", 5);
    }
}

void met_evaluate(const DeviceVec *all, MetricsReport *report) {
    int64_t *risks = NULL;
    int64_t total = 0;
    size_t index = 0;
    memset(report, 0, sizeof(MetricsReport));
    report->count = (int64_t)all->len;
    for (index = 0; index < all->len; index += 1) {
        report->threats += all->items[index].threats;
        report->blocked += all->items[index].blocked;
    }
    if (report->count == 0) {
        return;
    }
    risks = (int64_t *)malloc(all->len * sizeof(int64_t));
    if (risks == NULL) {
        return;
    }
    for (index = 0; index < all->len; index += 1) {
        total += all->items[index].risk;
        risks[index] = all->items[index].risk;
    }
    qsort(risks, all->len, sizeof(int64_t), cmp_risk);
    report->mean = total / report->count;
    report->median = risks[(size_t)((report->count - 1) / 2)];
    report->max_risk = risks[all->len - 1];
    report->p90 = risks[(size_t)(((report->count - 1) * 90) / 100)];
    free(risks);
}

void met_render(const MetricsReport *report) {
    if (report->count == 0) {
        printf("REPORT EMPTY\n");
        return;
    }
    printf("REPORT count=%" PRId64 " blocked=%" PRId64 " threats=%" PRId64 "\n", report->count,
           report->blocked, report->threats);
    printf("REPORT mean=%" PRId64 " median=%" PRId64 " max=%" PRId64 " p90=%" PRId64 "\n",
           report->mean, report->median, report->max_risk, report->p90);
}
