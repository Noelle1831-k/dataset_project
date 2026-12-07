#include "common.h"

StatusCode dom_build_record(int64_t id, const char *path, int64_t size,
                            const char *category, Record *record) {
    if (id < 1 || id > 999999) return ST_BAD_ARG;
    if (size < 0 || size > 2147483647) return ST_BAD_ARG;
    if (path == NULL || strlen(path) == 0 || strlen(path) > 64) return ST_BAD_ARG;
    for (size_t i = 0; path[i] != '\0'; ++i) {
        if (isspace((unsigned char)path[i])) return ST_BAD_ARG;
    }
    size_t cat_len = category == NULL ? 0 : strlen(category);
    if (cat_len == 0 || cat_len > 32) return ST_BAD_ARG;
    if (category[0] < 'a' || category[0] > 'z') return ST_BAD_ARG;
    for (size_t i = 0; i < cat_len; ++i) {
        char ch = category[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
              ch == '_')) return ST_BAD_ARG;
    }
    memset(record, 0, sizeof(Record));
    record->id = id;
    record->size = size;
    snprintf(record->path, sizeof(record->path), "%s", path);
    snprintf(record->category, sizeof(record->category), "%s", category);
    return ST_OK;
}

void dom_describe(const Record *record, char *buffer, size_t cap) {
    snprintf(buffer, cap, "id=%" PRId64 " path=%s size=%" PRId64
             " category=%s", record->id, record->path, record->size,
             record->category);
}

int dom_compare_records(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->size != b->size) return a->size > b->size ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_SYNTAX: return "SYNTAX";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}
