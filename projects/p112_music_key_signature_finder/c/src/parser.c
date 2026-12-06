#include "app.h"

static const char *NOTE_NAMES[12] = {"C",  "C#", "D",  "D#", "E",  "F",
                                     "F#", "G",  "G#", "A",  "A#", "B"};

int parse_integer(const char *token, int *value) {
    size_t start = 0;
    size_t index;
    long long magnitude = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (index = start; token[index] != '\0'; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483647LL) {
            return 0;
        }
    }
    if (token[0] == '-') {
        *value = (int)(-magnitude);
    } else {
        *value = (int)magnitude;
    }
    return 1;
}

int parse_positive(const char *token, int *value) {
    int parsed = 0;
    if (!parse_integer(token, &parsed) || parsed <= 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_pitch(const char *token, int *pitch) {
    int numeric = 0;
    size_t length;
    char letter;
    int base = 0;
    if (token == NULL) {
        return 0;
    }
    if (parse_integer(token, &numeric)) {
        if (numeric < 0 || numeric > 11) {
            return 0;
        }
        *pitch = numeric;
        return 1;
    }
    length = strlen(token);
    if (length < 1 || length > 2) {
        return 0;
    }
    letter = token[0];
    if (letter >= 'a' && letter <= 'z') {
        letter = (char)(letter - 32);
    }
    if (letter == 'C') {
        base = 0;
    } else if (letter == 'D') {
        base = 2;
    } else if (letter == 'E') {
        base = 4;
    } else if (letter == 'F') {
        base = 5;
    } else if (letter == 'G') {
        base = 7;
    } else if (letter == 'A') {
        base = 9;
    } else if (letter == 'B') {
        base = 11;
    } else {
        return 0;
    }
    if (length == 2) {
        char accidental = token[1];
        if (accidental == '#') {
            base += 1;
        } else if (accidental == 'b' || accidental == 'B') {
            base -= 1;
        } else {
            return 0;
        }
    }
    *pitch = ((base % 12) + 12) % 12;
    return 1;
}

int parse_notes(char **tokens, int count, int *notes, int maximum) {
    int index;
    if (count < 1 || count > maximum || maximum > NOTE_LIMIT) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        int pitch = 0;
        if (!parse_pitch(tokens[index], &pitch)) {
            return 0;
        }
        notes[index] = pitch;
    }
    return 1;
}

const char *pitch_name(int pitch) {
    if (pitch < 0 || pitch > 11) {
        return "?";
    }
    return NOTE_NAMES[pitch];
}
