#include "common.h"

static const char *QUALITY_NAMES[] = {"maj", "min", "sus4", "min7", "dom7", "dim7"};
static const int64_t BONUS[] = {30, 10, 50, 20, 40, 25, 15};
static const int64_t TENSION[] = {100, 120, 140, 160, 180, 220};

const char *dom_quality_name(QualityCode quality) {
    return QUALITY_NAMES[(int)quality];
}

int dom_quality_from_name(const char *name) {
    for (int index = 0; index < 6; index += 1) {
        if (strcmp(name, QUALITY_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int dom_root_index(char root) {
    const char *position = strchr("CDEFGAB", root);
    return position == NULL ? -1 : (int)(position - "CDEFGAB");
}

int64_t dom_interval_bonus(char previous_root, char root) {
    if (previous_root == '\0') {
        return 0;
    }
    int distance = abs(dom_root_index(previous_root) - dom_root_index(root));
    int folded = distance < 7 - distance ? distance : 7 - distance;
    return BONUS[folded];
}

int64_t dom_tension(QualityCode quality) {
    return TENSION[(int)quality];
}

int64_t dom_score(char root, QualityCode quality, int beats, char previous_root) {
    return dom_tension(quality) + dom_interval_bonus(previous_root, root) + (int64_t)beats * 5;
}

void dom_make_chord(Chord *chord, const char *id, char root, QualityCode quality, int beats, int seq) {
    snprintf(chord->id, sizeof(chord->id), "%s", id);
    chord->root = root;
    chord->quality = quality;
    chord->beats = beats;
    chord->seq = seq;
}

void dom_row(char *buffer, size_t size, const Chord *chord, char previous_root) {
    snprintf(buffer, size, "CHORD %s %c %s %d %" PRId64, chord->id, chord->root,
             dom_quality_name(chord->quality), chord->beats,
             dom_score(chord->root, chord->quality, chord->beats, previous_root));
}
