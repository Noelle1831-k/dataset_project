#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int compare_keys(const void *left, const void *right) {
    const GroupKey *a = left;
    const GroupKey *b = right;
    return strcmp(a->text, b->text);
}

void reply_reset(Reply *reply) {
    reply->count = 0;
    reply->status = ST_OK;
}

void reply_push(Reply *reply, const char *format, ...) {
    if (reply->count >= MAX_REPLY_LINES) {
        return;
    }
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(reply->lines[reply->count], MAX_LINE, format, arguments);
    va_end(arguments);
    reply->count++;
}

void met_summarize(const int64_t *values, int count, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    if (count <= 0) {
        return;
    }
    int64_t ordered[MAX_RECORDS];
    for (int index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    stats->count = count;
    for (int index = 0; index < count; index++) {
        stats->total += ordered[index];
    }
    stats->mean = stats->total / count;
    if (count % 2 == 1) {
        stats->median = ordered[count / 2];
    } else {
        stats->median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    int64_t rank = (INT64_C(90) * count + 99) / 100;
    int position = rank <= 1 ? 0 : (int)(rank - 1);
    stats->p90 = ordered[position];
    stats->min = ordered[0];
    stats->max = ordered[count - 1];
}

int met_group_keys(const MediaFile *records, int count, const char *by, GroupKey *keys) {
    int key_count = 0;
    for (int index = 0; index < count; index++) {
        const char *value = strcmp(by, "kind") == 0 ? records[index].kind : records[index].folder;
        bool found = false;
        for (int key = 0; key < key_count; key++) {
            if (strcmp(keys[key].text, value) == 0) {
                found = true;
                break;
            }
        }
        if (!found && key_count < MAX_GROUPS) {
            strcpy(keys[key_count].text, value);
            key_count++;
        }
    }
    qsort(keys, (size_t)key_count, sizeof(GroupKey), compare_keys);
    return key_count;
}

int met_collect_values(const MediaFile *records, int count, const char *by,
                       const char *key, int64_t *values) {
    int value_count = 0;
    for (int index = 0; index < count; index++) {
        const char *value = strcmp(by, "kind") == 0 ? records[index].kind : records[index].folder;
        if (strcmp(value, key) == 0 && value_count < MAX_RECORDS) {
            values[value_count++] = records[index].size;
        }
    }
    return value_count;
}

void met_format_group(Reply *reply, const char *key, const Stats *stats) {
    reply_push(reply, "GROUP key=%s count=%d total=%" PRId64 " mean=%" PRId64
               " median=%" PRId64 " min=%" PRId64 " max=%" PRId64 " p90=%" PRId64,
               key, stats->count, stats->total, stats->mean, stats->median,
               stats->min, stats->max, stats->p90);
}
