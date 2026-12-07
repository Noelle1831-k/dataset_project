#include "app.h"

const char *check_unit_args(long long factor, long long offset) {
    if (factor < FACTOR_MIN || factor > FACTOR_MAX) {
        return "ERR RANGE";
    }
    if (offset < -OFFSET_ABS || offset > OFFSET_ABS) {
        return "ERR RANGE";
    }
    return NULL;
}

void define_unit(char *out, size_t cap, Store *store, const char *name,
                 const char *dim, long long factor, long long offset) {
    const char *bad = check_unit_args(factor, offset);
    if (bad != NULL) {
        snprintf(out, cap, "%s", bad);
        return;
    }
    if (store_exists(store, name)) {
        snprintf(out, cap, "ERR DUPLICATE");
        return;
    }
    store_insert(store, name, dim, factor, offset, false);
    snprintf(out, cap, "OK DEFINED %s", name);
}

void remove_unit(char *out, size_t cap, Store *store, const char *name) {
    if (!store_exists(store, name)) {
        snprintf(out, cap, "ERR UNKNOWN_UNIT");
        return;
    }
    if (store_is_builtin(store, name)) {
        snprintf(out, cap, "ERR BUILTIN");
        return;
    }
    store_remove(store, name, NULL);
    snprintf(out, cap, "OK REMOVED %s", name);
}

bool convert_value(Store *store, long long value, const char *src, const char *dst,
                   long long *out, const char **err) {
    if (value > VALUE_MAX || value < -VALUE_MAX) {
        *err = "ERR RANGE";
        return false;
    }
    Unit *a = store_get(store, src);
    Unit *b = store_get(store, dst);
    if (a == NULL || b == NULL) {
        *err = "ERR UNKNOWN_UNIT";
        return false;
    }
    if (strcmp(a->dim, b->dim) != 0) {
        *err = "ERR DIM_MISMATCH";
        return false;
    }
    long long base = a->factor * value + a->offset;
    long long delta = base - b->offset;
    bool ok = false;
    long long result = scaled_div(delta, b->factor, &ok);
    if (!ok) {
        *err = "ERR RANGE";
        return false;
    }
    *out = result;
    return true;
}

bool batch_values(Store *store, const char *src, const char *dst,
                  const long long *values, int n, long long *results,
                  const char **err) {
    if (n == 0) {
        *err = "ERR EMPTY_BATCH";
        return false;
    }
    int i = 0;
    while (i < n) {
        long long out = 0;
        const char *step = NULL;
        if (!convert_value(store, values[i], src, dst, &out, &step)) {
            *err = step;
            return false;
        }
        results[i] = out;
        i += 1;
    }
    return true;
}
