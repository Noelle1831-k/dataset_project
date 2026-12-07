#include "common.h"

static const int STYLE_PATTERNS[4][5] = {
    {3, 7, 12, 16, 19},
    {4, 7, 11, 14, 18},
    {2, 5, 9, 12, 16},
    {5, 8, 12, 17, 21}
};

static const char *STYLE_NAMES[4] = {"CLASSIC", "JAZZ", "FOLK", "CINEMA"};

int dom_style_index(const char *token) {
    if (token == NULL) {
        return -1;
    }
    char upper[MAX_STYLE_LEN + 1];
    const size_t length = strlen(token);
    if (length == 0 || length > MAX_STYLE_LEN) {
        return -1;
    }
    for (size_t i = 0; i < length; ++i) {
        upper[i] = (char)toupper((unsigned char)token[i]);
    }
    upper[length] = '\0';
    for (int index = 0; index < 4; ++index) {
        if (strcmp(upper, STYLE_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *dom_style_name(int style_index) {
    if (style_index < 0 || style_index >= 4) {
        return NULL;
    }
    return STYLE_NAMES[style_index];
}

void dom_compute(Track *track) {
    const int *pattern = STYLE_PATTERNS[track->style_index];
    const int64_t voices = 2 + track->level / 30;
    track->harmony_count = 0;
    track->total_interval = 0;
    track->tension = 0;
    for (int index = 0; index < track->note_count; ++index) {
        const int64_t base = track->notes[index];
        for (int64_t voice = 0; voice < voices; ++voice) {
            const int64_t raw = base + pattern[voice] +
                                ((track->key + 2 * (int64_t)index + track->level) % 3) - 1;
            if (raw < 0 || raw > 127) {
                ++track->tension;
            }
            track->harmony[track->harmony_count++] = raw < 0 ? 0 : (raw > 127 ? 127 : raw);
            track->total_interval += raw - base;
        }
    }
    int64_t low = 127;
    int64_t high = 0;
    for (int i = 0; i < track->harmony_count; ++i) {
        if (track->harmony[i] < low) {
            low = track->harmony[i];
        }
        if (track->harmony[i] > high) {
            high = track->harmony[i];
        }
    }
    track->span = track->harmony_count == 0 ? 0 : high - low;
    track->score = (track->total_interval * 5 +
                    (int64_t)track->harmony_count * 11 +
                    track->level * 7 + (int64_t)track->note_count * 13) / 10;
}

void dom_build(Track *track, const char *id, int64_t key, int style_index,
               int64_t level, const int64_t *notes, int note_count) {
    memset(track, 0, sizeof(Track));
    snprintf(track->id, sizeof(track->id), "%s", id);
    track->key = key;
    track->style_index = style_index;
    snprintf(track->style, sizeof(track->style), "%s", STYLE_NAMES[style_index]);
    track->level = level;
    track->note_count = note_count;
    for (int i = 0; i < note_count; ++i) {
        track->notes[i] = notes[i];
    }
    dom_compute(track);
}

void dom_clone(const Track *source, Track *target) {
    *target = *source;
}
