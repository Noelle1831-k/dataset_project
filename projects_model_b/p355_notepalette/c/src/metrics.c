#include "common.h"

void met_stats(const Palette *palette, Stats *out) {
    memset(out, 0, sizeof(*out));
    out->count = palette->count;
    if (palette->count == 0) return;
    int64_t sat_total = 0;
    int64_t val_total = 0;
    int64_t min_lum = 255;
    int64_t max_lum = 0;
    for (int i = 0; i < palette->count; i++) {
        const Color *color = &palette->colors[i];
        sat_total += color->sat;
        val_total += color->val;
        if (color->lum < min_lum) min_lum = color->lum;
        if (color->lum > max_lum) max_lum = color->lum;
    }
    out->mean_sat = sat_total / out->count;
    out->mean_val = val_total / out->count;
    out->contrast = (max_lum - min_lum) * 10000 / 255;
    int64_t drift = llabs(out->mean_sat - 5000) + llabs(out->mean_val - 5000);
    out->balance = 10000 - drift;
    if (out->balance < 0) out->balance = 0;
}

void met_render_detail(const Palette *palette, const Stats *stats, const Color colors[], int count) {
    printf("REPORT pid=%s name=%s category=%s layout=%s colors=%" PRId64
           " mean_sat=%" PRId64 " mean_val=%" PRId64 " contrast=%" PRId64
           " balance=%" PRId64 "\n",
           palette->pid, palette->name, palette->category, palette->layout,
           stats->count, stats->mean_sat, stats->mean_val, stats->contrast, stats->balance);
    for (int i = 0; i < count; i++) {
        const Color *color = &colors[i];
        printf("C %d %s role=%s hue=%" PRId64 " sat=%" PRId64 " val=%" PRId64
               " lum=%" PRId64 " note=%s\n",
               i + 1, color->hex, color->role, color->hue, color->sat,
               color->val, color->lum, color->note);
    }
}

void met_render_filter(const char *category, const char *sort_key, int matched,
                       const FilterRow rows[], int shown) {
    printf("FILTER category=%s sort=%s matched=%d shown=%d\n",
           category, sort_key, matched, shown);
    for (int i = 0; i < shown; i++) {
        const FilterRow *row = &rows[i];
        printf("P %s name=%s colors=%" PRId64 " balance=%" PRId64
               " contrast=%" PRId64 "\n",
               row->palette->pid, row->palette->name, row->stats.count,
               row->stats.balance, row->stats.contrast);
    }
}

void met_render_rank(const char *metric, int total, const RankRow rows[], int shown) {
    printf("RANK metric=%s total=%d shown=%d\n", metric, total, shown);
    for (int i = 0; i < shown; i++) {
        const RankRow *row = &rows[i];
        printf("R %d %s name=%s %s=%" PRId64 " colors=%d\n",
               i + 1, row->palette->pid, row->palette->name, metric,
               row->value, row->palette->count);
    }
}
