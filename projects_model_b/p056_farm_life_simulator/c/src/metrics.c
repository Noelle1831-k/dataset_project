#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (int slot = 0; slot < count; slot += 1) {
        total += values[slot];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_PLOTS];
    if (count <= 0) {
        return 0;
    }
    for (int slot = 0; slot < count; slot += 1) {
        ordered[slot] = values[slot];
    }
    for (int left = 1; left < count; left += 1) {
        int64_t hold = ordered[left];
        int right = left - 1;
        while (right >= 0 && ordered[right] > hold) {
            ordered[right + 1] = ordered[right];
            right -= 1;
        }
        ordered[right + 1] = hold;
    }
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

void met_top(const Registry *reg, char *out, size_t out_size) {
    int64_t best_qty = -1;
    const char *best_name = NULL;
    if (reg->item_count == 0) {
        snprintf(out, out_size, "-");
        return;
    }
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        if (reg->items[slot].qty > best_qty) {
            best_qty = reg->items[slot].qty;
        }
    }
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        if (reg->items[slot].qty == best_qty &&
            (best_name == NULL || strcmp(reg->items[slot].item, best_name) < 0)) {
            best_name = reg->items[slot].item;
        }
    }
    snprintf(out, out_size, "%s", best_name == NULL ? "-" : best_name);
}

bool met_report(Registry *reg, OutLines *out, Fault *fault) {
    int64_t progress[MAX_PLOTS];
    int planted = 0;
    int64_t ready = 0;
    int64_t qty_total = 0;
    int64_t item_count = 0;
    int64_t max_progress = 0;
    char top[MAX_NAME];
    (void)fault;
    for (int slot = 0; slot < reg->plot_count; slot += 1) {
        Plot *plot = &reg->plots[slot];
        if (plot->crop[0] == '\0') {
            continue;
        }
        progress[planted] = plot->progress;
        planted += 1;
        if (plot->progress >= dom_crop(plot->crop)->need) {
            ready += 1;
        }
        if (plot->progress > max_progress) {
            max_progress = plot->progress;
        }
    }
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        qty_total += reg->items[slot].qty;
        if (reg->items[slot].qty > 0) {
            item_count += 1;
        }
    }
    met_top(reg, top, sizeof(top));
    out_addf(out, "REPORT tick=%" PRId64 " season=%s weather=%s cash=%" PRId64,
             reg->tick, dom_season(reg->tick), dom_weather(reg->tick), reg->cash);
    out_addf(out, "STAT plots=%d planted=%d ready=%" PRId64 " mean=%" PRId64
                  " median=%" PRId64 " max=%" PRId64,
             reg->plot_count, planted, ready, met_mean(progress, planted),
             met_median(progress, planted), max_progress);
    out_addf(out, "STAT pens=%d stocked=%d starved=%" PRId64 " produced=%" PRId64,
             reg->pen_count, reg_stocked(reg), reg_starved_total(reg), reg_produced_total(reg));
    out_addf(out, "STAT items=%" PRId64 " qty=%" PRId64 " value=%" PRId64 " top=%s",
             item_count, qty_total, reg_inventory_value(reg), top);
    out_add(out, "END");
    return true;
}
