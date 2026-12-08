#include "common.h"

static bool srch_matches(const Action *item, const QueryOptions *opts)
{
    if (strcmp(opts->status, "ok") == 0 && item->status != ACT_OK) {
        return false;
    }
    if (strcmp(opts->status, "void") == 0 && item->status != ACT_VOID) {
        return false;
    }
    if (opts->has_kind && item->kind != opts->kind) {
        return false;
    }
    if (opts->has_low && item->amount < opts->low) {
        return false;
    }
    if (opts->has_high && item->amount > opts->high) {
        return false;
    }
    return true;
}

static bool srch_before(const Action *left, const Action *right, const char *mode)
{
    if (strcmp(mode, "top") == 0) {
        if (left->amount != right->amount) {
            return left->amount > right->amount;
        }
        return left->id < right->id;
    }
    if (strcmp(mode, "amount") == 0) {
        if (left->amount != right->amount) {
            return left->amount < right->amount;
        }
        return left->id < right->id;
    }
    return left->id < right->id;
}

static void srch_sort(const Action *rows[], size_t count, const char *mode)
{
    for (size_t index = 1; index < count; index++) {
        const Action *moving = rows[index];
        size_t cursor = index;
        while (cursor > 0 && srch_before(moving, rows[cursor - 1], mode)) {
            rows[cursor] = rows[cursor - 1];
            cursor--;
        }
        rows[cursor] = moving;
    }
}

size_t srch_run(const Registry *reg, const QueryOptions *opts,
                const Action *rows[], size_t max_rows)
{
    size_t count = 0;
    for (size_t index = 0; index < reg->count; index++) {
        const Action *item = &reg->items[index];
        if (!srch_matches(item, opts)) {
            continue;
        }
        if (count >= max_rows) {
            break;
        }
        rows[count++] = item;
    }
    if (count > 1) {
        srch_sort(rows, count, opts->mode);
    }
    if (opts->limit > 0 && count > (size_t)opts->limit) {
        count = (size_t)opts->limit;
    }
    return count;
}
