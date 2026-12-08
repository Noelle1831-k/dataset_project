#include "common.h"

bool dom_valid_field(const char *name, int64_t value) {
    if (strcmp(name, "duration") == 0) return value >= 100 && value <= 600000;
    if (strcmp(name, "fps") == 0) return value >= 1 && value <= 240;
    if (strcmp(name, "width") == 0) return value >= 16 && value <= 7680;
    if (strcmp(name, "height") == 0) return value >= 16 && value <= 4320;
    if (strcmp(name, "bitrate") == 0) return value >= 100 && value <= 200000;
    if (strcmp(name, "quality") == 0) return value >= 0 && value <= 1000;
    return false;
}

StatusCode dom_assemble(const char *pid, char ids[][LEX_ID_CAP], int count,
                        const char *mode, int64_t requested, Registry *reg, Project *out) {
    Clip *selected[MAX_CLIP_IDS];
    int i;
    int64_t total = 0, penalty = 0, quality_sum = 0, mean_quality, raw;
    int clamped = 0;
    for (i = 0; i < count; i++) {
        selected[i] = reg_find_clip(reg, ids[i]);
        if (selected[i] == NULL) return ST_NOT_FOUND;
        total += selected[i]->duration;
    }
    for (i = 0; i + 1 < count; i++) {
        Clip *left = selected[i], *right = selected[i + 1];
        int cap_div = strcmp(mode, "fade") == 0 ? 2 : 3;
        int64_t cap = (left->duration < right->duration ? left->duration : right->duration) / cap_div;
        int64_t overlap = strcmp(mode, "cut") == 0 ? 0 : (requested < cap ? requested : cap);
        if (strcmp(mode, "cut") != 0 && overlap < requested) clamped++;
        total -= overlap;
        int64_t pixels = llabs((int64_t)left->width * left->height -
                               (int64_t)right->width * right->height);
        int64_t bitrate = llabs((int64_t)left->bitrate - right->bitrate);
        int64_t pen_pixels = pixels / 500, pen_bits = bitrate / 25;
        penalty += pen_pixels < 1200 ? pen_pixels : 1200;
        penalty += pen_bits < 600 ? pen_bits : 600;
        penalty += llabs((int64_t)left->fps - right->fps) * 20;
    }
    for (i = 0; i < count; i++) quality_sum += selected[i]->quality;
    mean_quality = quality_sum / count;
    raw = mean_quality * 10 - penalty +
          (strcmp(mode, "fade") == 0 ? 120 : (strcmp(mode, "wipe") == 0 ? 80 : 0));
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", pid);
    for (i = 0; i < count; i++) snprintf(out->clip_ids[i], LEX_ID_CAP, "%s", ids[i]);
    out->clip_count = count;
    snprintf(out->mode, sizeof(out->mode), "%s", mode);
    out->requested = requested;
    out->total = total;
    out->smooth = (int)(raw < 0 ? 0 : (raw > 10000 ? 10000 : raw));
    out->clamped = clamped;
    snprintf(out->alerts, sizeof(out->alerts), "NONE");
    if (total > 180000) snprintf(out->alerts, sizeof(out->alerts), "LONG_FORM");
    if (out->smooth < 6000) {
        if (strcmp(out->alerts, "NONE") == 0) snprintf(out->alerts, sizeof(out->alerts), "LOW_SMOOTHNESS");
        else strncat(out->alerts, "|LOW_SMOOTHNESS", sizeof(out->alerts) - strlen(out->alerts) - 1);
    }
    return ST_OK;
}
