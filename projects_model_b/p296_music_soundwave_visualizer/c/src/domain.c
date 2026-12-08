#include "common.h"

static const char *STYLE_NAMES[4] = {"wave", "bar", "radial", "particle"};
static const char *COLOR_NAMES[5] = {"amber", "cyan", "magenta", "lime", "ice"};
static const i64 STYLE_LOW[4] = {9, 6, 11, 5};
static const i64 STYLE_MID[4] = {13, 11, 8, 15};
static const i64 STYLE_HIGH[4] = {6, 10, 8, 7};
static const i64 COLOR_BIAS[5] = {3, 7, 11, 5, 13};

static int style_index(const char *style) {
    for (int index = 0; index < 4; ++index) {
        if (strcmp(style, STYLE_NAMES[index]) == 0) return index;
    }
    return -1;
}

static int color_index(const char *color) {
    for (int index = 0; index < 5; ++index) {
        if (strcmp(color, COLOR_NAMES[index]) == 0) return index;
    }
    return -1;
}

i64 dom_checksum(const char *track_id) {
    i64 total = 0;
    for (size_t index = 0; track_id[index] != '\0'; ++index) {
        total = (total * 131 + (i64)(unsigned char)track_id[index]) % 100003;
    }
    return total;
}

StatusCode dom_make_track(const char *track_id, i64 bpm, i64 duration,
                          const char *style, const char *color, i64 zoom,
                          Track *out) {
    if (strlen(track_id) == 0 || strlen(track_id) > 16) return ST_BAD_ARG;
    int style_number = style_index(style);
    int color_number = color_index(color);
    if (style_number < 0 || color_number < 0) return ST_BAD_ARG;
    if (bpm < 40 || bpm > 240) return ST_RANGE;
    if (duration < 1000 || duration > 600000) return ST_RANGE;
    if (zoom < 50 || zoom > 200) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, track_id);
    out->bpm = bpm;
    out->duration = duration;
    strcpy(out->style, STYLE_NAMES[style_number]);
    strcpy(out->color, COLOR_NAMES[color_number]);
    out->zoom = zoom;
    return ST_OK;
}

void dom_visual(const Track *track, Visual *out) {
    int style_number = style_index(track->style);
    int color_number = color_index(track->color);
    i64 seed = dom_checksum(track->id);
    i64 bias = COLOR_BIAS[color_number];
    i64 low = (track->bpm * 19 + seed / 7 + seed % 11 + bias * 11 +
               STYLE_LOW[style_number] * 13) % 1000;
    i64 mid = (track->duration / 100 + seed / 13 +
               STYLE_MID[style_number] * 17 + track->zoom * 7 + bias * 5) % 1000;
    i64 high = (track->bpm * 7 + track->duration / 133 + seed / 29 +
                STYLE_HIGH[style_number] * 19 + bias * 17) % 1000;
    i64 factor_total = STYLE_LOW[style_number] + STYLE_MID[style_number] +
                       STYLE_HIGH[style_number];
    i64 raw = low * 5 + mid * 3 + high * 2 + track->bpm * 13 +
              track->zoom * 17 + bias * 29 + factor_total * 31 + seed % 211;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, track->id);
    out->bpm = track->bpm;
    out->duration = track->duration;
    strcpy(out->style, track->style);
    strcpy(out->color, track->color);
    out->zoom = track->zoom;
    out->score = (raw * 10000) / 20000;
    out->peak = low > mid ? low : mid;
    if (high > out->peak) out->peak = high;
    out->energy = low + mid + high;
    out->complexity = factor_total * 3 + bias + (seed % 97) / 9;
    out->low = low;
    out->mid = mid;
    out->high = high;
    if (low >= mid && low >= high) strcpy(out->band, "low");
    else if (high >= mid) strcpy(out->band, "high");
    else strcpy(out->band, "mid");
}
