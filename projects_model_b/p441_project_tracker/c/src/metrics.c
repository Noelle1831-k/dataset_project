#include "common.h"

void out_init(OutBuf *out) {
    out->cap = (size_t)1 << 20;
    out->data = (char *)malloc(out->cap);
    out->len = 0;
    if (out->data != NULL) {
        out->data[0] = '\0';
    }
}

void out_reset(OutBuf *out) {
    out->len = 0;
    if (out->data != NULL) {
        out->data[0] = '\0';
    }
}

void out_line(OutBuf *out, const char *line) {
    if (out->data == NULL) {
        return;
    }
    size_t needed = strlen(line) + 1;
    if (out->len + needed >= out->cap) {
        return;
    }
    memcpy(out->data + out->len, line, needed - 1);
    out->len += needed - 1;
    out->data[out->len++] = '\n';
    out->data[out->len] = '\0';
}

void out_free(OutBuf *out) {
    free(out->data);
    out->data = NULL;
    out->len = 0;
    out->cap = 0;
}

static int compare_i64(const void *left, const void *right) {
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

static int64_t compute_median(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void met_report(const Registry *reg, OutBuf *out) {
    int count = 0;
    Project **projects = reg_sorted(reg, &count);
    int64_t budget_total = 0;
    int64_t progress_total = 0;
    int64_t risk_total = 0;
    int64_t *progress_values = (int64_t *)malloc((size_t)(count > 0 ? count : 1) * sizeof(int64_t));
    for (int i = 0; i < count; i++) {
        budget_total += projects[i]->budget;
        progress_total += projects[i]->progress;
        risk_total += dom_risk(projects[i]);
        progress_values[i] = projects[i]->progress;
    }
    int64_t budget_mean = 0;
    int64_t progress_mean = 0;
    if (count > 0) {
        budget_mean = budget_total / count;
        progress_mean = progress_total / count;
    }
    int64_t median = compute_median(progress_values, count);
    int64_t counts[3] = {0, 0, 0};
    reg_status_counts(reg, counts);
    char line[320];
    snprintf(line, sizeof(line),
             "REPORT count=%d budget_total=%" PRId64 " budget_mean=%" PRId64
             " progress_mean=%" PRId64 " progress_median=%" PRId64
             " risk_total=%" PRId64 " status_open=%" PRId64
             " status_hold=%" PRId64 " status_done=%" PRId64,
             count, budget_total, budget_mean, progress_mean, median, risk_total,
             counts[0], counts[1], counts[2]);
    out_line(out, line);
    for (int i = 0; i < count; i++) {
        if (dom_stalled(projects[i])) {
            char alert[96];
            snprintf(alert, sizeof(alert), "ALERT id=%s reason=STALLED", projects[i]->pid);
            out_line(out, alert);
        }
    }
    free(progress_values);
    free(projects);
}
