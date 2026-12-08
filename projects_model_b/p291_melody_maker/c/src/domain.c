#include "common.h"

static const char *STYLE_NAMES[] = {"pop", "jazz", "classical", "rock", "folk", "edm"};
static const char *INSTRUMENT_NAMES[] = {"piano", "guitar", "violin", "flute", "synth", "drums"};

StatusCode dom_normalize_style(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length >= cap) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
    for (size_t index = 0; index < sizeof(STYLE_NAMES) / sizeof(STYLE_NAMES[0]); ++index) {
        if (strcmp(out, STYLE_NAMES[index]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode dom_normalize_instrument(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length >= cap) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
    for (size_t index = 0; index < sizeof(INSTRUMENT_NAMES) / sizeof(INSTRUMENT_NAMES[0]); ++index) {
        if (strcmp(out, INSTRUMENT_NAMES[index]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode dom_build_track(const char *id, const char *style,
                           const char *instrument, int64_t tempo, Track *out) {
    memset(out, 0, sizeof(*out));
    if (strlen(id) >= sizeof(out->id)) return ST_BAD_ARG;
    memcpy(out->id, id, strlen(id) + 1);
    StatusCode status = dom_normalize_style(style, out->style, sizeof(out->style));
    if (status != ST_OK) return status;
    status = dom_normalize_instrument(instrument, out->instrument, sizeof(out->instrument));
    if (status != ST_OK) return status;
    out->tempo = (int)tempo;
    out->note_count = 0;
    return ST_OK;
}

StatusCode dom_build_note(const char *text, int dur, int vel, Note *out) {
    int midi = 0;
    char canonical[NOTE_CAP];
    if (!lex_note_midi(text, &midi, canonical, sizeof(canonical))) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    memcpy(out->name, canonical, strlen(canonical) + 1);
    out->midi = midi;
    out->dur = dur;
    out->vel = vel;
    return ST_OK;
}

int64_t dom_beats(const Track *track) {
    int64_t total = 0;
    for (int index = 0; index < track->note_count; ++index) total += track->notes[index].dur;
    return total;
}

int64_t dom_velocity(const Track *track) {
    int64_t total = 0;
    for (int index = 0; index < track->note_count; ++index) total += track->notes[index].vel;
    return total;
}

void dom_bounds(const Track *track, int *low, int *high) {
    if (track->note_count == 0) {
        *low = -1;
        *high = -1;
        return;
    }
    int minimum = track->notes[0].midi;
    int maximum = minimum;
    for (int index = 1; index < track->note_count; ++index) {
        if (track->notes[index].midi < minimum) minimum = track->notes[index].midi;
        if (track->notes[index].midi > maximum) maximum = track->notes[index].midi;
    }
    *low = minimum;
    *high = maximum;
}
