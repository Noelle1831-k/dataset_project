#include "app.h"

void set_err(char *out, const char *code) {
    snprintf(out, OUT_SIZE, "ERR %s", code);
}

void set_ok(char *out, const char *head) {
    snprintf(out, OUT_SIZE, "OK %s", head);
}

void append_field(char *out, const char *field) {
    size_t used = strlen(out);
    if (used < OUT_SIZE - 1) {
        snprintf(out + used, OUT_SIZE - used, " %s", field);
    }
}

void global_stats(const Store *store, long long out[5]) {
    long long pixels = 0;
    long long total = 0;
    long long acc = 0;
    for (int i = 0; i < store->count; ++i) {
        const Layer *layer = &store->items[i];
        Totals summary = totals(layer);
        pixels += (long long)layer->w * (long long)layer->h;
        total += summary.total;
        acc = (acc * 131 + checksum(layer)) % MODULUS;
    }
    out[0] = store->count;
    out[1] = pixels;
    out[2] = total;
    out[3] = pixels > 0 ? total / pixels : 0;
    out[4] = acc;
}

void global_line(const Store *store, char *out) {
    long long values[5];
    char field[48];
    global_stats(store, values);
    set_ok(out, "STATS ALL");
    for (int i = 0; i < 5; ++i) {
        snprintf(field, sizeof(field), "%lld", values[i]);
        append_field(out, field);
    }
}
