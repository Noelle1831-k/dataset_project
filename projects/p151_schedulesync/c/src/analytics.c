#include "app.h"

typedef struct Span {
    long long left;
    long long right;
} Span;

static int compare_spans(const void *left, const void *right) {
    const Span *a = (const Span *)left;
    const Span *b = (const Span *)right;
    if (a->left != b->left) {
        return a->left < b->left ? -1 : 1;
    }
    if (a->right != b->right) {
        return a->right < b->right ? -1 : 1;
    }
    return 0;
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static long long merged_busy(Task **rows, int count, long long begin,
                             long long end) {
    Span spans[STORE_CAP];
    int span_count = 0;
    for (int index = 0; index < count; index += 1) {
        long long left = rows[index]->start > begin ? rows[index]->start : begin;
        long long right = rows[index]->start + rows[index]->duration;
        if (right > end) {
            right = end;
        }
        if (left < right) {
            spans[span_count].left = left;
            spans[span_count].right = right;
            span_count += 1;
        }
    }
    qsort(spans, (size_t)span_count, sizeof(Span), compare_spans);
    long long total = 0;
    long long cursor = 0;
    for (int index = 0; index < span_count; index += 1) {
        if (index == 0 || spans[index].left > cursor) {
            total += spans[index].right - spans[index].left;
            cursor = spans[index].right;
        } else if (spans[index].right > cursor) {
            total += spans[index].right - cursor;
            cursor = spans[index].right;
        }
    }
    return total;
}

static long long conflict_pairs(Task **rows, int count, long long begin,
                                long long end) {
    long long pairs = 0;
    for (int first = 0; first < count; first += 1) {
        for (int second = first + 1; second < count; second += 1) {
            long long left = begin;
            long long right = end;
            if (rows[first]->start > left) {
                left = rows[first]->start;
            }
            if (rows[second]->start > left) {
                left = rows[second]->start;
            }
            long long first_end = rows[first]->start + rows[first]->duration;
            long long second_end = rows[second]->start + rows[second]->duration;
            if (first_end < right) {
                right = first_end;
            }
            if (second_end < right) {
                right = second_end;
            }
            if (left < right) {
                pairs += 1;
            }
        }
    }
    return pairs;
}

void report_print(Store *store, FILE *out, long long begin, long long end) {
    Task *rows[STORE_CAP];
    int durations[STORE_CAP];
    int count = query_collect(store, begin, end, 0, false, rows, STORE_CAP);
    long long width = end - begin;
    long long busy = merged_busy(rows, count, begin, end);
    long long util = width > 0 ? (busy * 10000) / width : 0;
    long long conflicts = conflict_pairs(rows, count, begin, end);
    long long sum = 0;
    long long average = 0;
    long long median = 0;
    for (int index = 0; index < count; index += 1) {
        durations[index] = rows[index]->duration;
    }
    qsort(durations, (size_t)count, sizeof(int), compare_ints);
    for (int index = 0; index < count; index += 1) {
        sum += durations[index];
    }
    if (count > 0) {
        average = sum / count;
        median = durations[(count - 1) / 2];
    }
    fprintf(out, "REPORT %d %lld %lld %lld %lld %lld\n", count, busy, util,
            conflicts, average, median);
}
