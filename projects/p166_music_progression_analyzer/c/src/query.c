#include "app.h"

static const char *ROMAN_MAJOR[12] = {
    "I", "bII", "II", "bIII", "III", "IV", "bV", "V", "bVI", "VI", "bVII", "VII"
};
static const char *ROMAN_MINOR[12] = {
    "I", "bII", "II", "III", "#III", "IV", "#IV", "V", "VI", "#VI", "VII", "#VII"
};

static int contains_offset(const int *scale, int offset) {
    int i = 0;
    while (i < 7) {
        if (scale[i] == offset) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int chord_tension(int pc, int qual, int key_root, const char *mode) {
    const int *scale = strcmp(mode, "maj") == 0 ? MAJOR_SCALE : MINOR_SCALE;
    int offset = (pc - key_root) % 12;
    if (offset < 0) {
        offset += 12;
    }
    int base = QUALITY_TENSION[qual];
    if (!contains_offset(scale, offset)) {
        return base + 2;
    }
    return base;
}

const char *roman_numeral(int pc, int key_root, const char *mode, int qual) {
    static char buffer[8];
    int offset = (pc - key_root) % 12;
    if (offset < 0) {
        offset += 12;
    }
    const char *label = strcmp(mode, "maj") == 0 ? ROMAN_MAJOR[offset] : ROMAN_MINOR[offset];
    int lower = qual == 1 || qual == 2 || qual == 5;
    if (!lower) {
        return label;
    }
    int i = 0;
    while (label[i] != '\0' && i < 7) {
        char ch = label[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        buffer[i] = ch;
        i += 1;
    }
    buffer[i] = '\0';
    return buffer;
}

void chord_rows(const Track *track, int lo, int hi) {
    int end = hi < 0 ? track->len - 1 : hi;
    int index = lo;
    while (index <= end) {
        if (index < 0 || index >= track->len) {
            index += 1;
            continue;
        }
        Chord chord = track->chords[index];
        char canonical[16];
        canonical_chord(chord, canonical);
        printf("CHORD %d %s %s %d\n", index, canonical,
               roman_numeral(chord.pc, track->root, track->mode, chord.qual),
               chord_tension(chord.pc, chord.qual, track->root, track->mode));
        index += 1;
    }
}

Pattern interval_pattern(const Chord *chords, int len) {
    Pattern pattern;
    pattern.count = 0;
    pattern.first = 0;
    pattern.second = 0;
    if (len < 3) {
        return pattern;
    }
    int deltas[MAX_CHORDS];
    int i = 0;
    while (i + 1 < len) {
        deltas[i] = (chords[i + 1].pc - chords[i].pc + 12) % 12;
        i += 1;
    }
    int windows = len - 2;
    i = 0;
    while (i < windows) {
        int a = deltas[i];
        int b = deltas[i + 1];
        int tally = 0;
        int j = 0;
        while (j < windows) {
            if (deltas[j] == a && deltas[j + 1] == b) {
                tally += 1;
            }
            j += 1;
        }
        if (tally > pattern.count ||
            (tally == pattern.count && (a < pattern.first || (a == pattern.first && b < pattern.second)))) {
            pattern.count = tally;
            pattern.first = a;
            pattern.second = b;
        }
        i += 1;
    }
    return pattern;
}
