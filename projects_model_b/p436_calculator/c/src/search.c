#include "common.h"

static int srch_rank_cmp(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->rid != b->rid) {
        return a->rid < b->rid ? -1 : 1;
    }
    return 0;
}

bool srch_compare(const char *op, int64_t left, int64_t right) {
    if (strcmp(op, "EQ") == 0) {
        return left == right;
    }
    if (strcmp(op, "NE") == 0) {
        return left != right;
    }
    if (strcmp(op, "LT") == 0) {
        return left < right;
    }
    if (strcmp(op, "LE") == 0) {
        return left <= right;
    }
    if (strcmp(op, "GT") == 0) {
        return left > right;
    }
    return left >= right;
}

int srch_filter(Registry *reg, const char *kind, const char *status, const char *op,
                int64_t target, Record *out, int cap) {
    int total = reg_count(reg);
    if (total <= 0 || cap <= 0 || out == NULL) {
        return 0;
    }
    Record *pool = (Record *)malloc(sizeof(Record) * (size_t)total);
    if (pool == NULL) {
        return 0;
    }
    int stored = reg_collect(reg, pool, total, false);
    int kept = 0;
    for (int index = 0; index < stored && kept < cap; index += 1) {
        const Record *record = &pool[index];
        if (strcmp(kind, SCOPE_ALL) != 0 && strcmp(record->kind, kind) != 0) {
            continue;
        }
        if (strcmp(status, SCOPE_ALL) != 0 && strcmp(record->status, status) != 0) {
            continue;
        }
        if (srch_compare(op, record->value, target)) {
            out[kept] = *record;
            kept += 1;
        }
    }
    free(pool);
    qsort(out, (size_t)kept, sizeof(Record), srch_rank_cmp);
    return kept;
}

int srch_leaderboard(Registry *reg, int64_t limit, const char *kind, Record *out, int cap) {
    int live = reg_count_status(reg, STATUS_ACTIVE);
    if (live <= 0 || cap <= 0 || out == NULL) {
        return 0;
    }
    Record *pool = (Record *)malloc(sizeof(Record) * (size_t)live);
    if (pool == NULL) {
        return 0;
    }
    int stored = reg_collect(reg, pool, live, true);
    int kept = 0;
    for (int index = 0; index < stored; index += 1) {
        if (strcmp(kind, SCOPE_ALL) == 0 || strcmp(pool[index].kind, kind) == 0) {
            pool[kept] = pool[index];
            kept += 1;
        }
    }
    qsort(pool, (size_t)kept, sizeof(Record), srch_rank_cmp);
    int64_t room = limit < (int64_t)cap ? limit : (int64_t)cap;
    int rows = kept < (int)room ? kept : (int)room;
    for (int index = 0; index < rows; index += 1) {
        out[index] = pool[index];
    }
    free(pool);
    return rows;
}

void srch_render_filter(const Record *records, int count) {
    printf("FILTER %d\n", count);
    for (int index = 0; index < count; index += 1) {
        const Record *record = &records[index];
        printf("%" PRId64 " %s %s %" PRId64 " %s\n", record->rid, record->name, record->kind,
               record->value, record->status);
    }
}

void srch_render_leaderboard(const Record *records, int count) {
    printf("LEADERBOARD %d\n", count);
    for (int index = 0; index < count; index += 1) {
        const Record *record = &records[index];
        printf("%d %" PRId64 " %s %" PRId64 "\n", index + 1, record->rid, record->name,
               record->value);
    }
}

int64_t srch_kind_total(const Registry *reg, const char *kind) {
    int live = reg_count_status(reg, STATUS_ACTIVE);
    if (live <= 0) {
        return 0;
    }
    Record *pool = (Record *)malloc(sizeof(Record) * (size_t)live);
    if (pool == NULL) {
        return 0;
    }
    int stored = reg_collect(reg, pool, live, true);
    int64_t total = 0;
    for (int index = 0; index < stored; index += 1) {
        if (strcmp(kind, SCOPE_ALL) == 0 || strcmp(pool[index].kind, kind) == 0) {
            total += pool[index].value;
        }
    }
    free(pool);
    return total;
}

bool srch_is_kind(const char *token) {
    return strcmp(token, SCOPE_ALL) == 0 || dom_is_kind(token);
}
