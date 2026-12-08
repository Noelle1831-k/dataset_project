#include "common.h"

bool dom_valid_style(const char *style) {
    return strcmp(style, "wave") == 0 || strcmp(style, "bars") == 0 ||
           strcmp(style, "heat") == 0;
}

bool dom_create_track(const char *id, int64_t base_bpm, int bars, const char *style,
                      Track *out) {
    int index = 0;
    if (id == NULL || strlen(id) >= MAX_ID || strlen(style) >= MAX_STYLE) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, MAX_ID - 1);
    strncpy(out->style, style, MAX_STYLE - 1);
    out->bars = bars;
    out->values = (int64_t *)malloc(sizeof(int64_t) * (size_t)bars);
    if (out->values == NULL) {
        return false;
    }
    for (index = 0; index < bars; ++index) {
        out->values[index] = base_bpm + ((index * 3) % 7) - 3;
    }
    return true;
}

void dom_free_track(Track *track) {
    if (track != NULL && track->values != NULL) {
        free(track->values);
        track->values = NULL;
    }
}
