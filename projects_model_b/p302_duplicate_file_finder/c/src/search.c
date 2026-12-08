#include "common.h"

static const char *filter_keys[] = {"min_size", "max_size", "name", "prefix", "hash", "limit"};

static int cmp_filter(const void *left, const void *right) {
    const FileRecord *a = (const FileRecord *)left;
    const FileRecord *b = (const FileRecord *)right;
    int order;
    if (a->size > b->size) return -1;
    if (a->size < b->size) return 1;
    order = strcmp(a->name, b->name);
    if (order != 0) return order;
    return strcmp(a->id, b->id);
}

static int cmp_group(const void *left, const void *right) {
    const Group *a = (const Group *)left;
    const Group *b = (const Group *)right;
    if (a->reclaim > b->reclaim) return -1;
    if (a->reclaim < b->reclaim) return 1;
    if (a->size > b->size) return -1;
    if (a->size < b->size) return 1;
    return strcmp(a->hash, b->hash);
}

StatusCode srch_prepare_filter(const Parsed *parsed, FilterSpec *out) {
    const char *raw;
    StatusCode status;
    int64_t value;
    memset(out, 0, sizeof(*out));
    out->high = MAX_SIZE;
    out->limit = 20;
    status = lex_require_only(parsed, filter_keys, 6);
    if (status != ST_OK) return status;
    if ((raw = lex_get(parsed, "min_size")) != NULL) {
        status = lex_parse_uint(raw, 0, MAX_SIZE, &out->low);
        if (status != ST_OK) return status;
    }
    if ((raw = lex_get(parsed, "max_size")) != NULL) {
        status = lex_parse_uint(raw, 0, MAX_SIZE, &out->high);
        if (status != ST_OK) return status;
    }
    if (out->low > out->high) return ST_RANGE;
    if ((raw = lex_get(parsed, "name")) != NULL) {
        if (dom_valid_name(raw) != ST_OK) return ST_BAD_ARG;
        strcpy(out->name, raw); out->has_name = 1;
    }
    if ((raw = lex_get(parsed, "prefix")) != NULL) {
        static const char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";
        size_t len = strlen(raw);
        size_t i;
        if (len < 1 || len > 16) return ST_BAD_ARG;
        for (i = 0; i < len; ++i) if (strchr(chars, raw[i]) == NULL) return ST_BAD_ARG;
        strcpy(out->prefix, raw); out->has_prefix = 1;
    }
    if ((raw = lex_get(parsed, "hash")) != NULL) {
        if (dom_valid_hash(raw) != ST_OK) return ST_BAD_ARG;
        strcpy(out->hash, raw); out->has_hash = 1;
    }
    if ((raw = lex_get(parsed, "limit")) != NULL) {
        status = lex_parse_uint(raw, 1, MAX_LIMIT, &value);
        if (status != ST_OK) return status;
        out->limit = (size_t)value;
    }
    return ST_OK;
}

int srch_filter(const Registry *reg, const FilterSpec *spec, FileRecord *out) {
    int i, n = 0;
    for (i = 0; i < reg->count; ++i) {
        const FileRecord *record = &reg->items[i];
        if (record->size < spec->low || record->size > spec->high) continue;
        if (spec->has_name && strcmp(record->name, spec->name) != 0) continue;
        if (spec->has_prefix && strncmp(record->name, spec->prefix, strlen(spec->prefix)) != 0) continue;
        if (spec->has_hash && strcmp(record->hash, spec->hash) != 0) continue;
        out[n++] = *record;
    }
    qsort(out, (size_t)n, sizeof(FileRecord), cmp_filter);
    return n;
}

int srch_build_groups(const Registry *reg, Group *out) {
    char used[MAX_ACTIVE] = {0};
    int i, j, count = 0;
    for (i = 0; i < reg->count; ++i) {
        FileRecord files[MAX_ACTIVE];
        int n = 0;
        if (used[i]) continue;
        for (j = 0; j < reg->count; ++j) {
            if (reg->items[j].size == reg->items[i].size && strcmp(reg->items[j].hash, reg->items[i].hash) == 0) {
                files[n++] = reg->items[j];
                used[j] = 1;
            }
        }
        if (n < 2 || count >= MAX_GROUPS) continue;
        qsort(files, (size_t)n, sizeof(FileRecord), dom_cmp_name);
        out[count].size = files[0].size;
        strcpy(out[count].hash, files[0].hash);
        out[count].count = n;
        out[count].reclaim = files[0].size * (n - 1);
        strcpy(out[count].keep, files[0].id);
        ++count;
    }
    qsort(out, (size_t)count, sizeof(Group), cmp_group);
    return count;
}

void srch_totals(const Group *groups, int count, int64_t *duplicates, int64_t *reclaim) {
    int i;
    *duplicates = 0;
    *reclaim = 0;
    for (i = 0; i < count; ++i) {
        *duplicates += groups[i].count - 1;
        *reclaim += groups[i].reclaim;
    }
}
