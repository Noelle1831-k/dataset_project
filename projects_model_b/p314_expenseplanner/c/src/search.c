#include "common.h"

static int64_t srch_primary(const Expense *row, const char *sort_key) {
    if (strcmp(sort_key, "amount") == 0) {
        return row->amount;
    }
    if (strcmp(sort_key, "day") == 0) {
        return row->day;
    }
    return row->ident;
}

static bool srch_before(const Expense *left, const Expense *right,
                        const char *sort_key, bool descending) {
    int64_t a = srch_primary(left, sort_key);
    int64_t b = srch_primary(right, sort_key);
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return left->ident < right->ident;
}

static void srch_sort(Expense *rows, size_t count, const char *sort_key,
                      bool descending) {
    for (size_t outer = 1; outer < count; ++outer) {
        Expense held = rows[outer];
        size_t inner = outer;
        while (inner > 0 && srch_before(&held, &rows[inner - 1], sort_key, descending)) {
            rows[inner] = rows[inner - 1];
            inner -= 1;
        }
        rows[inner] = held;
    }
}

int srch_filter(const Registry *registry, const char *period,
                const FilterOptions *options, Output *output) {
    Expense *rows = NULL;
    size_t count = 0;
    int status = reg_period_rows(registry, period, &rows, &count);
    if (status != 0) {
        out_add(output, "ERR MEMORY");
        return -1;
    }
    size_t kept = 0;
    for (size_t index = 0; index < count; ++index) {
        const Expense *row = &rows[index];
        if (options->has_category && strcmp(row->category, options->category) != 0) {
            continue;
        }
        if (options->has_min && row->amount < options->min) {
            continue;
        }
        if (options->has_max && row->amount > options->max) {
            continue;
        }
        rows[kept] = *row;
        kept += 1;
    }
    if (kept == 0) {
        out_add(output, "NONE");
        free(rows);
        return 0;
    }
    bool descending = strcmp(options->order, "desc") == 0;
    srch_sort(rows, kept, options->sort, descending);
    size_t emit = kept;
    if (options->has_limit && (uint64_t)options->limit < (uint64_t)emit) {
        emit = (size_t)options->limit;
    }
    for (size_t index = 0; index < emit; ++index) {
        char line[OUT_LINE_MAX];
        dom_row_line(&rows[index], line, sizeof(line));
        out_add(output, line);
    }
    free(rows);
    return (int)emit;
}
