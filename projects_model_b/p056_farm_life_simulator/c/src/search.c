#include "common.h"

typedef struct {
    int id;
    char name[MAX_NAME];
    int64_t value;
} Row;

static int cmp_id(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    return (a->id > b->id) - (a->id < b->id);
}

static int cmp_name(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    int order = strcmp(a->name, b->name);
    if (order != 0) {
        return order;
    }
    return cmp_id(left, right);
}

static int cmp_value(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return cmp_id(left, right);
}

bool srch_filter(Registry *reg, const PairList *pairs, OutLines *out, Fault *fault) {
    const char *raw_kind = lex_find(pairs, "kind");
    const char *raw_sort = lex_find(pairs, "sort");
    char kind[MAX_NAME];
    char sort_key[MAX_NAME];
    int64_t minimum = 0;
    int64_t limit = 0;
    Row rows[MAX_PLOTS];
    int row_count = 0;
    int64_t total = 0;
    if (raw_kind == NULL) {
        return fault_set(fault, "ERR MISSING_ARG");
    }
    snprintf(kind, sizeof(kind), "%s", raw_kind);
    for (size_t pos = 0; kind[pos] != '\0'; pos += 1) {
        kind[pos] = (char)tolower((unsigned char)kind[pos]);
    }
    if (strcmp(kind, "crop") != 0 && strcmp(kind, "animal") != 0) {
        return fault_set(fault, "ERR BAD_KIND");
    }
    snprintf(sort_key, sizeof(sort_key), "%s", raw_sort == NULL ? "id" : raw_sort);
    for (size_t pos = 0; sort_key[pos] != '\0'; pos += 1) {
        sort_key[pos] = (char)tolower((unsigned char)sort_key[pos]);
    }
    if (strcmp(sort_key, "id") != 0 && strcmp(sort_key, "name") != 0 &&
        strcmp(sort_key, "value") != 0) {
        return fault_set(fault, "ERR BAD_SORT");
    }
    if (!lex_optional(pairs, "min", 0, 0, 100000, &minimum, fault)) {
        return false;
    }
    if (!lex_optional(pairs, "limit", 0, 0, 50, &limit, fault)) {
        return false;
    }
    if (strcmp(kind, "crop") == 0) {
        for (int slot = 0; slot < reg->plot_count; slot += 1) {
            Plot *plot = &reg->plots[slot];
            if (plot->crop[0] != '\0' && plot->progress >= minimum) {
                rows[row_count].id = plot->id;
                snprintf(rows[row_count].name, MAX_NAME, "%s", plot->crop);
                rows[row_count].value = plot->progress;
                row_count += 1;
            }
        }
    } else {
        for (int slot = 0; slot < reg->pen_count; slot += 1) {
            Pen *pen = &reg->pens[slot];
            if (pen->animal[0] != '\0' && pen->produced >= minimum) {
                rows[row_count].id = pen->id;
                snprintf(rows[row_count].name, MAX_NAME, "%s", pen->animal);
                rows[row_count].value = pen->produced;
                row_count += 1;
            }
        }
    }
    if (strcmp(sort_key, "name") == 0) {
        qsort(rows, (size_t)row_count, sizeof(Row), cmp_name);
    } else if (strcmp(sort_key, "value") == 0) {
        qsort(rows, (size_t)row_count, sizeof(Row), cmp_value);
    } else {
        qsort(rows, (size_t)row_count, sizeof(Row), cmp_id);
    }
    if (limit > 0 && (int64_t)row_count > limit) {
        row_count = (int)limit;
    }
    for (int slot = 0; slot < row_count; slot += 1) {
        total += rows[slot].value;
        out_addf(out, "ROW id=%d kind=%s name=%s value=%" PRId64,
                 rows[slot].id, kind, rows[slot].name, rows[slot].value);
    }
    out_addf(out, "END count=%d total=%" PRId64, row_count, total);
    return true;
}
