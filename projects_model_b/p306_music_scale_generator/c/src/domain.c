#include "common.h"

static const char *const SCALE_NAMES[] = {
    "major", "minor", "dorian", "pentatonic", "blues", "chromatic"
};
static const int SCALE_RECIPES[][12] = {
    {0, 2, 4, 5, 7, 9, 11, -1, -1, -1, -1, -1},
    {0, 2, 3, 5, 7, 8, 10, -1, -1, -1, -1, -1},
    {0, 2, 3, 5, 7, 9, 10, -1, -1, -1, -1, -1},
    {0, 2, 4, 7, 9, -1, -1, -1, -1, -1, -1, -1},
    {0, 3, 5, 6, 7, 10, -1, -1, -1, -1, -1, -1},
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}
};
static const char *const NOTE_NAMES[] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

int dom_scale_index(const char *scale) {
    for (int index = 0; index < 6; index++) {
        if (strcmp(scale, SCALE_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int dom_note_count(const char *scale) {
    int index = dom_scale_index(scale);
    if (index < 0) {
        return 0;
    }
    int count = 0;
    while (count < 12 && SCALE_RECIPES[index][count] >= 0) {
        count++;
    }
    return count;
}

StatusCode dom_parse_root(const char *token, int *pitch) {
    bool digits = token[0] != '\0';
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            digits = false;
            break;
        }
    }
    if (digits) {
        errno = 0;
        long value = strtol(token, NULL, 10);
        if (errno == ERANGE || value < 0 || value > 11) {
            return ST_RANGE;
        }
        *pitch = (int)value;
        return ST_OK;
    }
    for (int index = 0; index < 12; index++) {
        if (strcmp(token, NOTE_NAMES[index]) == 0) {
            *pitch = index;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

const char *dom_root_name(int pitch) {
    return pitch >= 0 && pitch <= 11 ? NOTE_NAMES[pitch] : NULL;
}

int dom_notes(int root, const char *scale, int *notes) {
    int slot = dom_scale_index(scale);
    if (slot < 0) {
        return 0;
    }
    int count = 0;
    while (count < 12 && SCALE_RECIPES[slot][count] >= 0) {
        notes[count] = (root + SCALE_RECIPES[slot][count]) % 12;
        count++;
    }
    return count;
}

StatusCode dom_build(const char *id, int root, const char *scale, int tempo, ScaleEntity *entity) {
    if (dom_scale_index(scale) < 0) {
        return ST_BAD_ARG;
    }
    if (root < 0 || root > 11 || tempo < 40 || tempo > 240) {
        return ST_RANGE;
    }
    if (strlen(id) > MAX_ID || strlen(scale) > MAX_SCALE_NAME) {
        return ST_BAD_ARG;
    }
    snprintf(entity->id, sizeof(entity->id), "%s", id);
    snprintf(entity->scale, sizeof(entity->scale), "%s", scale);
    entity->root = root;
    entity->tempo = tempo;
    entity->shift = 0;
    return ST_OK;
}

StatusCode dom_transpose(const ScaleEntity *entity, int semitones, ScaleEntity *shifted) {
    if (semitones < -24 || semitones > 24) {
        return ST_RANGE;
    }
    *shifted = *entity;
    shifted->root = (entity->root + semitones) % 12;
    if (shifted->root < 0) {
        shifted->root += 12;
    }
    shifted->shift = entity->shift + semitones;
    return ST_OK;
}

int dom_span(const ScaleEntity *entity) {
    int index = dom_scale_index(entity->scale);
    if (index < 0) {
        return 0;
    }
    int last = 0;
    for (int slot = 0; slot < 12 && SCALE_RECIPES[index][slot] >= 0; slot++) {
        last = SCALE_RECIPES[index][slot];
    }
    return last;
}

int64_t dom_score(const ScaleEntity *entity) {
    return (int64_t)dom_span(entity) * 100 + (int64_t)dom_note_count(entity->scale) * 10 +
           entity->tempo;
}

bool dom_valid(const ScaleEntity *entity) {
    return entity->id[0] != '\0' && dom_scale_index(entity->scale) >= 0 &&
           entity->root >= 0 && entity->root <= 11 &&
           entity->tempo >= 40 && entity->tempo <= 240;
}
