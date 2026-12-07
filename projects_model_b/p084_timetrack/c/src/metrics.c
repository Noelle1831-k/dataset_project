#include "common.h"

static int value_compare(const void *left_ptr, const void *right_ptr) {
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

void met_compute_report(const Activity *entries, size_t count, Report *report) {
    memset(report, 0, sizeof(Report));
    if (count == 0) {
        return;
    }
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        return;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) {
        values[index] = entries[index].minutes;
        total += entries[index].minutes;
    }
    qsort(values, count, sizeof(int64_t), value_compare);
    int64_t amount = (int64_t)count;
    int64_t middle = amount / 2;
    int64_t median;
    if (amount % 2 == 0) {
        median = (values[middle - 1] + values[middle]) / 2;
    } else {
        median = values[middle];
    }
    size_t p90_index = (size_t)((9 * amount - 1) / 10);
    report->count = amount;
    report->total = total;
    report->mean = total / amount;
    report->median = median;
    report->p90 = values[p90_index];
    report->maximum = values[count - 1];
    report->minimum = values[0];
    free(values);
}

void met_print_report(FILE *output, const Report *report) {
    fprintf(output, "REPORT %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
            " %" PRId64 " %" PRId64 " %" PRId64 "\n",
            report->count, report->total, report->mean, report->median,
            report->p90, report->maximum, report->minimum);
}

void met_print_query(FILE *output, size_t matched, const Activity *rows, size_t count) {
    fprintf(output, "RESULT %zu\n", matched);
    char row[64];
    for (size_t index = 0; index < count; ++index) {
        dom_format_row(&rows[index], row, sizeof(row));
        fprintf(output, "%s\n", row);
    }
}

void met_print_board(FILE *output, const CategoryRow *rows, size_t total,
                     size_t selected) {
    fprintf(output, "BOARD %zu %zu\n", selected, total);
    for (size_t index = 0; index < selected; ++index) {
        fprintf(output, "CAT %s %" PRId64 " %" PRId64 "\n",
                rows[index].category, rows[index].total, rows[index].count);
    }
}
