#include "app.h"

static const char *NOTE_LETTERS = "CDEFGAB";
static const int NOTE_BASES[7] = {0, 2, 4, 5, 7, 9, 11};
static const char *NOTE_NAMES[12] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};
static const char *QUALITY_NAMES[7] = {"maj", "min", "dim", "aug", "dom7", "min7", "maj7"};

static int word_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return ch == '_';
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            if (length < TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int_strict(const char *token, long long *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return 0;
    }
    size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start == length) {
        return 0;
    }
    long long value = 0;
    size_t i = start;
    while (i < length) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        value = value * 10 + (token[i] - '0');
        i += 1;
    }
    *out = sign * value;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 16 || strcmp(token, "ALL") == 0) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        if (!word_char(token[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_note(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 2) {
        return -1;
    }
    const char *found = strchr(NOTE_LETTERS, token[0]);
    if (found == NULL) {
        return -1;
    }
    int pc = NOTE_BASES[found - NOTE_LETTERS];
    if (length == 2) {
        if (token[1] == '#') {
            pc += 1;
        } else if (token[1] == 'b') {
            pc -= 1;
        } else {
            return -1;
        }
    }
    return (pc % 12 + 12) % 12;
}

void note_name(int pc, char *out) {
    const char *name = NOTE_NAMES[(pc % 12 + 12) % 12];
    strcpy(out, name);
}

int parse_chord(const char *token, Chord *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return 0;
    }
    const char *colon = strchr(token, ':');
    if (colon != NULL && strchr(colon + 1, ':') != NULL) {
        return 0;
    }
    size_t note_length = colon == NULL ? length : (size_t)(colon - token);
    if (note_length == 0 || note_length > 2) {
        return 0;
    }
    char note[3];
    memcpy(note, token, note_length);
    note[note_length] = '\0';
    const char *quality = colon == NULL ? "maj" : colon + 1;
    int qual = -1;
    int i = 0;
    while (i < 7) {
        if (strcmp(quality, QUALITY_NAMES[i]) == 0) {
            qual = i;
            break;
        }
        i += 1;
    }
    if (qual < 0) {
        return 0;
    }
    int pc = parse_note(note);
    if (pc < 0) {
        return 0;
    }
    out->pc = pc;
    out->qual = qual;
    return 1;
}

void canonical_chord(Chord chord, char *out) {
    sprintf(out, "%s:%s", NOTE_NAMES[chord.pc % 12], QUALITY_NAMES[chord.qual]);
}
