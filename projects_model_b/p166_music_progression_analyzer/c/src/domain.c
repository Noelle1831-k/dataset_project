#include "common.h"

const char QUALITY_NAMES[7][QUALITY_CAP] = {"maj", "min", "dim", "aug", "7", "maj7", "min7"};
static const int QUALITY_WEIGHTS[7] = {0, 1, 4, 5, 2, 2, 2};
static const int MOVEMENT[12] = {0, 4, 3, 1, 2, 1, 4, 0, 3, 1, 2, 4};

StatusCode dom_decode_note(const char *raw, Note *out) {
    static const char *const SPELLINGS[17] = {
        "C", "C#", "DB", "D", "D#", "EB", "E", "F", "F#", "GB",
        "G", "G#", "AB", "A", "A#", "BB", "B"
    };
    static const int PITCHES[17] = {0, 1, 1, 2, 3, 3, 4, 5, 6, 6, 7, 8, 8, 9, 10, 10, 11};
    size_t length = strlen(raw);
    char name[NOTE_CAP];
    char upper[NOTE_CAP];
    if (length != 1 && length != 2) {
        return ST_BAD_ARG;
    }
    name[0] = (char)toupper((unsigned char)raw[0]);
    if (name[0] < 'A' || name[0] > 'G') {
        return ST_BAD_ARG;
    }
    name[1] = '\0';
    if (length == 2) {
        if (raw[1] != '#' && raw[1] != 'b') {
            return ST_BAD_ARG;
        }
        name[1] = raw[1];
        name[2] = '\0';
    }
    strcpy(upper, name);
    for (size_t i = 0; upper[i] != '\0'; ++i) {
        upper[i] = (char)toupper((unsigned char)upper[i]);
    }
    for (int i = 0; i < 17; ++i) {
        if (strcmp(upper, SPELLINGS[i]) == 0) {
            strcpy(out->name, name);
            out->pitch = PITCHES[i];
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

bool dom_valid_id(const char *ident) {
    size_t length = strlen(ident);
    if (length == 0 || length >= ID_CAP) {
        return false;
    }
    if (!isalpha((unsigned char)ident[0]) || (unsigned char)ident[0] > 127) {
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        unsigned char ch = (unsigned char)ident[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-') || ch > 127) {
            return false;
        }
    }
    return true;
}

int dom_quality_index(const char *quality) {
    for (int i = 0; i < 7; ++i) {
        if (strcmp(QUALITY_NAMES[i], quality) == 0) {
            return i;
        }
    }
    return -1;
}

const char *dom_quality_name(int index) {
    if (index < 0 || index >= 7) {
        return NULL;
    }
    return QUALITY_NAMES[index];
}

int dom_quality_weight(int index) {
    if (index < 0 || index >= 7) {
        return -1;
    }
    return QUALITY_WEIGHTS[index];
}

StatusCode dom_parse_chords(const char *raw, Chord *chords, int *count) {
    char buffer[512];
    char *piece;
    int used = 0;
    size_t length = strlen(raw);
    if (length == 0 || length >= sizeof(buffer)) {
        return ST_BAD_ARG;
    }
    if (raw[0] == ',' || raw[length - 1] == ',' || strstr(raw, ",,") != NULL) {
        return ST_BAD_ARG;
    }
    strcpy(buffer, raw);
    piece = strtok(buffer, ",");
    while (piece != NULL) {
        char root_text[8];
        char *colon = strchr(piece, ':');
        const char *quality = "maj";
        Note note;
        int quality_index;
        if (colon != NULL && strchr(colon + 1, ':') != NULL) {
            return ST_BAD_ARG;
        }
        if (colon == NULL) {
            if (strlen(piece) >= sizeof(root_text)) {
                return ST_BAD_ARG;
            }
            strcpy(root_text, piece);
        } else {
            size_t root_length = (size_t)(colon - piece);
            if (root_length == 0 || root_length >= sizeof(root_text)) {
                return ST_BAD_ARG;
            }
            memcpy(root_text, piece, root_length);
            root_text[root_length] = '\0';
            quality = colon + 1;
        }
        if (dom_decode_note(root_text, &note) != ST_OK) {
            return ST_BAD_ARG;
        }
        quality_index = dom_quality_index(quality);
        if (quality_index < 0) {
            return ST_BAD_ARG;
        }
        if (used >= MAX_CHORDS) {
            return ST_BAD_ARG;
        }
        strcpy(chords[used].root, note.name);
        chords[used].pitch = note.pitch;
        strcpy(chords[used].quality, quality);
        used += 1;
        piece = strtok(NULL, ",");
    }
    if (used == 0) {
        return ST_BAD_ARG;
    }
    *count = used;
    return ST_OK;
}

void dom_chord_text(const Chord *chord, char *out, size_t cap) {
    snprintf(out, cap, "%s:%s", chord->root, chord->quality);
}

void dom_progression_text(const Track *track, char *out, size_t cap) {
    size_t offset = 0;
    out[0] = '\0';
    for (int i = 0; i < track->length; ++i) {
        char text[32];
        size_t need;
        dom_chord_text(&track->chords[i], text, sizeof(text));
        need = strlen(text) + (i == 0 ? 0U : 1U);
        if (offset + need >= cap) {
            break;
        }
        if (i != 0) {
            out[offset++] = ',';
        }
        strcpy(out + offset, text);
        offset += strlen(text);
    }
}

StatusCode dom_build_track(Track *out, const char *ident, const char *key,
                           const char *mode, const Chord *chords, int count) {
    Note root;
    int64_t tension = 0;
    int distinct = 0;
    if (!dom_valid_id(ident) || count < 1 || count > MAX_CHORDS) {
        return ST_BAD_ARG;
    }
    if (dom_decode_note(key, &root) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (strcmp(mode, "major") != 0 && strcmp(mode, "minor") != 0) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->ident, ident);
    strcpy(out->key, root.name);
    strcpy(out->mode, mode);
    memcpy(out->chords, chords, (size_t)count * sizeof(Chord));
    out->length = count;
    for (int i = 0; i < count; ++i) {
        int index = dom_quality_index(chords[i].quality);
        if (index < 0) {
            return ST_BAD_ARG;
        }
        tension += QUALITY_WEIGHTS[index];
    }
    for (int i = 1; i < count; ++i) {
        int interval = (chords[i].pitch - chords[i - 1].pitch + 12) % 12;
        tension += MOVEMENT[interval];
    }
    out->tension = tension;
    out->complexity = tension * 1000 / count;
    if (out->complexity > 10000) {
        out->complexity = 10000;
    }
    for (int i = 0; i < count; ++i) {
        bool seen = false;
        for (int j = 0; j < i; ++j) {
            if (chords[j].pitch == chords[i].pitch) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct += 1;
        }
    }
    out->density = (int64_t)distinct * 10000 / count;
    return ST_OK;
}
