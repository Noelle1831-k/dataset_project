#include "common.h"

static const char *NOTE_NAMES[12] = {"C", "C#", "D", "D#", "E", "F",
                                     "F#", "G", "G#", "A", "A#", "B"};

const char *dom_note_label(int pitch) {
    int index = pitch % 12;
    if (index < 0) {
        index += 12;
    }
    return NOTE_NAMES[index];
}

StatusCode dom_make_scale(const char *sid, const char *name, int root, int octaves,
                          DomScale *out) {
    if (sid == NULL || name == NULL || sid[0] == '\0' || name[0] == '\0'
        || strlen(sid) > 16 || strlen(name) > 24) {
        return ST_BAD_VALUE;
    }
    if (root < 0 || root > 127 || octaves < 1 || octaves > 8) {
        return ST_BAD_VALUE;
    }
    memset(out, 0, sizeof(DomScale));
    strcpy(out->id, sid);
    strcpy(out->name, name);
    out->root = root;
    out->octaves = octaves;
    out->version = 1;
    return ST_OK;
}

int dom_find_pitch(const DomScale *scale, int pitch) {
    for (int i = 0; i < scale->count; i++) {
        if (scale->pitches[i].pitch == pitch) {
            return i;
        }
    }
    return -1;
}

int dom_scale_span(const DomScale *scale) {
    if (scale->count == 0) {
        return 0;
    }
    return scale->pitches[scale->count - 1].pitch - scale->pitches[0].pitch;
}

int dom_can_add(const DomScale *scale, int pitch) {
    return dom_find_pitch(scale, pitch) < 0 && scale->count < DOM_MAX_PITCHES;
}

int dom_insert_pitch(DomScale *scale, int pitch, const char *label) {
    if (scale->count >= DOM_MAX_PITCHES) {
        return 0;
    }
    int at = scale->count;
    for (int i = 0; i < scale->count; i++) {
        if (scale->pitches[i].pitch > pitch) {
            at = i;
            break;
        }
    }
    for (int i = scale->count; i > at; i--) {
        scale->pitches[i] = scale->pitches[i - 1];
    }
    scale->pitches[at].pitch = pitch;
    strncpy(scale->pitches[at].label, label, 8);
    scale->pitches[at].label[8] = '\0';
    scale->count++;
    scale->version++;
    return 1;
}

int dom_remove_pitch(DomScale *scale, int pitch) {
    int at = dom_find_pitch(scale, pitch);
    if (at < 0) {
        return 0;
    }
    for (int i = at; i < scale->count - 1; i++) {
        scale->pitches[i] = scale->pitches[i + 1];
    }
    scale->count--;
    scale->version++;
    return 1;
}

void dom_snapshot(const DomScale *scale, DomSnapshot *snapshot) {
    snapshot->count = scale->count;
    for (int i = 0; i < scale->count; i++) {
        snapshot->items[i] = scale->pitches[i];
    }
}

void dom_restore(DomScale *scale, const DomSnapshot *snapshot) {
    scale->count = snapshot->count;
    for (int i = 0; i < snapshot->count; i++) {
        scale->pitches[i] = snapshot->items[i];
    }
    scale->version++;
}
