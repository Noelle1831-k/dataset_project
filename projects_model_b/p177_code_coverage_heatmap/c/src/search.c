#include "common.h"

static int compare_text(const char *left, const char *right) {
    int order = strcmp(left, right);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

static int compare_filter_rows(const void *left_ptr, const void *right_ptr) {
    const FileRecord *left = (const FileRecord *)left_ptr;
    const FileRecord *right = (const FileRecord *)right_ptr;
    if (left->bps != right->bps) {
        return left->bps > right->bps ? -1 : 1;
    }
    int order = compare_text(left->path, right->path);
    if (order != 0) {
        return order;
    }
    return compare_text(left->file_id, right->file_id);
}

static int compare_risk_rows(const void *left_ptr, const void *right_ptr) {
    const FileRecord *left = (const FileRecord *)left_ptr;
    const FileRecord *right = (const FileRecord *)right_ptr;
    if (left->bps != right->bps) {
        return left->bps < right->bps ? -1 : 1;
    }
    int order = compare_text(left->path, right->path);
    if (order != 0) {
        return order;
    }
    return compare_text(left->file_id, right->file_id);
}

int srch_filter(const FileRecord *records, int count, int64_t minimum, int64_t maximum,
                FileRecord *output, int capacity) {
    int selected = 0;
    for (int index = 0; index < count && selected < capacity; index++) {
        if (records[index].bps >= minimum && records[index].bps <= maximum) {
            output[selected] = records[index];
            selected++;
        }
    }
    if (selected > 1) {
        qsort(output, (size_t)selected, sizeof(FileRecord), compare_filter_rows);
    }
    return selected;
}

int srch_risk_order(const FileRecord *records, int count, FileRecord *output, int capacity) {
    int copied = count < capacity ? count : capacity;
    for (int index = 0; index < copied; index++) {
        output[index] = records[index];
    }
    if (copied > 1) {
        qsort(output, (size_t)copied, sizeof(FileRecord), compare_risk_rows);
    }
    return copied;
}

int srch_top_k(const FileRecord *records, int count, int k, FileRecord *output, int capacity) {
    if (k <= 0) {
        return 0;
    }
    int ordered = srch_risk_order(records, count, output, capacity);
    if (k < ordered) {
        ordered = k;
    }
    return ordered;
}

void srch_print_filter(FILE *out, const FileRecord *records, int count) {
    fprintf(out, "RESULT %d\n", count);
    for (int index = 0; index < count; index++) {
        fprintf(out, "%s %s %" PRId64 " %s\n", records[index].file_id,
                records[index].path, records[index].bps, records[index].heat);
    }
}

void srch_print_leaderboard(FILE *out, const FileRecord *records, int count) {
    fprintf(out, "LEADERBOARD %d\n", count);
    for (int index = 0; index < count; index++) {
        fprintf(out, "%d %s %s %" PRId64 " %s\n", index + 1, records[index].file_id,
                records[index].path, records[index].bps, records[index].heat);
    }
}
