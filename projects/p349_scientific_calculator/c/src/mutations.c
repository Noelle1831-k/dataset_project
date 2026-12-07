#include "app.h"

static void format_error(char *out, size_t out_cap, const char *code) {
    snprintf(out, out_cap, "ERR %s", code);
}

void cmd_set(Store *store, History *history, const char *name, const char *expression, char *out, size_t out_cap) {
    if (!store_contains(store, name) && store_size(store) >= MAX_VARS) {
        format_error(out, out_cap, "CAPACITY");
        return;
    }
    long long value = 0;
    char error[32];
    if (!evaluate_expression(expression, store, &value, error, sizeof(error))) {
        format_error(out, out_cap, error);
        return;
    }
    history_record_set(history, store, name);
    if (!store_set(store, name, value)) {
        format_error(out, out_cap, "CAPACITY");
        return;
    }
    snprintf(out, out_cap, "OK %s %lld", name, value);
}

void cmd_delete(Store *store, History *history, const char *name, char *out, size_t out_cap) {
    if (!store_contains(store, name)) {
        format_error(out, out_cap, "UNKNOWN");
        return;
    }
    history_record_delete(history, store, name);
    store_delete(store, name);
    snprintf(out, out_cap, "OK %s", name);
}

void cmd_eval(const Store *store, const char *expression, char *out, size_t out_cap) {
    long long value = 0;
    char error[32];
    if (!evaluate_expression(expression, store, &value, error, sizeof(error))) {
        format_error(out, out_cap, error);
        return;
    }
    snprintf(out, out_cap, "RESULT %lld", value);
}
