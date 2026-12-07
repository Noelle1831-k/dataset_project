#include "common.h"

static int color_order(const Color *left, const Color *right) {
    if (left->hue != right->hue) return left->hue < right->hue ? -1 : 1;
    if (left->lum != right->lum) return left->lum > right->lum ? -1 : 1;
    int hex = strcmp(left->hex, right->hex);
    if (hex != 0) return hex;
    return strcmp(left->note, right->note);
}

void srch_sort_colors(Color colors[], int count) {
    for (int i = 1; i < count; i++) {
        Color held = colors[i];
        int j = i - 1;
        while (j >= 0 && color_order(&colors[j], &held) > 0) {
            colors[j + 1] = colors[j];
            j--;
        }
        colors[j + 1] = held;
    }
}

int64_t srch_stat_value(const Palette *palette, const char *sort_key) {
    Stats stats;
    met_stats(palette, &stats);
    if (strcmp(sort_key, "count") == 0) return stats.count;
    if (strcmp(sort_key, "contrast") == 0) return stats.contrast;
    return stats.balance;
}

static int name_order(const Palette *left, const Palette *right) {
    int name = strcmp(left->name, right->name);
    if (name != 0) return name;
    return strcmp(left->pid, right->pid);
}

static int stat_order(const Palette *left, const Palette *right, const char *sort_key) {
    int64_t left_value = srch_stat_value(left, sort_key);
    int64_t right_value = srch_stat_value(right, sort_key);
    if (left_value != right_value) return left_value > right_value ? -1 : 1;
    return strcmp(left->pid, right->pid);
}

int srch_filter(Registry *reg, const char *category, const char *sort_key,
                int limit, FilterRow rows[], int *matched) {
    Palette *candidates[MAX_PALETTES];
    int count = 0;
    for (int i = 0; i < reg->count; i++) {
        Palette *palette = &reg->items[i];
        if (strcmp(category, "all") == 0 || strcmp(palette->category, category) == 0) {
            candidates[count++] = palette;
        }
    }
    bool by_name = strcmp(sort_key, "name") == 0;
    for (int i = 1; i < count; i++) {
        Palette *held = candidates[i];
        int j = i - 1;
        while (j >= 0) {
            int order = by_name ? name_order(candidates[j], held)
                                : stat_order(candidates[j], held, sort_key);
            if (order <= 0) break;
            candidates[j + 1] = candidates[j];
            j--;
        }
        candidates[j + 1] = held;
    }
    *matched = count;
    int shown = count < limit ? count : limit;
    for (int i = 0; i < shown; i++) {
        rows[i].palette = candidates[i];
        met_stats(candidates[i], &rows[i].stats);
    }
    return shown;
}

int srch_rank(Registry *reg, const char *metric, int limit, RankRow rows[], int *total) {
    RankRow ordered[MAX_PALETTES];
    int count = reg->count;
    for (int i = 0; i < count; i++) {
        ordered[i].palette = &reg->items[i];
        if (strcmp(metric, "count") == 0) {
            ordered[i].value = ordered[i].palette->count;
        } else {
            ordered[i].value = srch_stat_value(ordered[i].palette, metric);
        }
    }
    for (int i = 1; i < count; i++) {
        RankRow held = ordered[i];
        int j = i - 1;
        while (j >= 0) {
            int order = 0;
            if (ordered[j].value != held.value) {
                order = ordered[j].value > held.value ? -1 : 1;
            } else {
                order = strcmp(ordered[j].palette->pid, held.palette->pid);
            }
            if (order <= 0) break;
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = held;
    }
    *total = count;
    int shown = count < limit ? count : limit;
    for (int i = 0; i < shown; i++) rows[i] = ordered[i];
    return shown;
}
