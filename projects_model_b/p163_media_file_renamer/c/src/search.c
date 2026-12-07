#include "common.h"

int srch_compare(const MediaFile *left, const MediaFile *right,
                 const char *sort_key, const char *order) {
    int primary = 0;
    if (strcmp(sort_key, "size") == 0) {
        primary = left->size < right->size ? -1 : (left->size > right->size ? 1 : 0);
    } else if (strcmp(sort_key, "kind") == 0) {
        primary = strcmp(left->kind, right->kind);
    } else if (strcmp(sort_key, "name") == 0) {
        primary = strcmp(left->name, right->name);
    } else {
        primary = strcmp(left->id, right->id);
    }
    if (primary != 0) {
        return strcmp(order, "asc") == 0 ? primary : -primary;
    }
    return strcmp(left->id, right->id);
}

void srch_scan(const MediaFile *records, int count, const char *kind,
               int64_t min_size, int64_t max_size, const char *folder,
               const char *sort_key, const char *order, int limit,
               MediaFile *rows, int *shown, int *total) {
    MediaFile matched[MAX_RECORDS];
    int matched_count = 0;
    for (int index = 0; index < count; index++) {
        if (strcmp(kind, "all") != 0 && strcmp(records[index].kind, kind) != 0) {
            continue;
        }
        if (strcmp(folder, "all") != 0 && strcmp(records[index].folder, folder) != 0) {
            continue;
        }
        if (records[index].size < min_size || records[index].size > max_size) {
            continue;
        }
        matched[matched_count++] = records[index];
    }
    for (int index = 1; index < matched_count; index++) {
        MediaFile key = matched[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_compare(&matched[position], &key, sort_key, order) > 0) {
            matched[position + 1] = matched[position];
            position--;
        }
        matched[position + 1] = key;
    }
    int visible = limit < matched_count ? limit : matched_count;
    for (int index = 0; index < visible; index++) {
        rows[index] = matched[index];
    }
    *shown = visible;
    *total = matched_count;
}

void srch_render(Reply *reply, const MediaFile *rows, int shown, int total) {
    reply_push(reply, "RESULT count=%d total=%d", shown, total);
    for (int index = 0; index < shown; index++) {
        reply_push(reply, "FILE id=%s name=%s kind=%s size=%" PRId64 " folder=%s",
                   rows[index].id, rows[index].name, rows[index].kind,
                   rows[index].size, rows[index].folder);
    }
}
