#include "app.h"

#include <ctype.h>

const char *ROOTS[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

const char *QUAL_NAMES[9] = {"maj", "min", "dom7", "maj7", "min7", "sus2", "sus4", "dim", "aug"};

const int QUAL_IVS[9][4] = {
    {0, 4, 7, 0}, {0, 3, 7, 0}, {0, 4, 7, 10}, {0, 4, 7, 11}, {0, 3, 7, 10},
    {0, 2, 7, 0}, {0, 5, 7, 0}, {0, 3, 6, 0}, {0, 4, 8, 0}};

const int QUAL_LEN[9] = {3, 3, 4, 4, 4, 3, 3, 3, 3};

static int ascii_lower(int ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return ch - 'A' + 'a';
    }
    return ch;
}

static int ci_equal(const char *left, const char *right) {
    int index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (ascii_lower(left[index]) != ascii_lower(right[index])) {
            return 0;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index > start && count < max_tokens) {
            size_t span = index - start;
            if (span > TOKEN_MAX - 1) {
                span = TOKEN_MAX - 1;
            }
            memcpy(tokens[count], line + start, span);
            tokens[count][span] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    if (token[0] == '+' || token[0] == '-') {
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long value = 0;
    for (; token[index] != '\0'; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
        value = value * 10 + (token[index] - '0');
        if (value > 100000L) {
            return 0;
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_root(const char *token, int *out) {
    for (int index = 0; index < 12; index += 1) {
        if (ci_equal(token, ROOTS[index])) {
            *out = index;
            return 1;
        }
    }
    return 0;
}

int quality_index(const char *name) {
    for (int index = 0; index < 9; index += 1) {
        if (ci_equal(name, QUAL_NAMES[index])) {
            return index;
        }
    }
    return -1;
}

int parse_quality(const char *token, char *out) {
    int index = quality_index(token);
    if (index < 0) {
        return 0;
    }
    strcpy(out, QUAL_NAMES[index]);
    return 1;
}

const char *note_name(int root, int shift) {
    return ROOTS[(root + shift) % 12];
}

int token_equals(const char *token, const char *word) {
    return ci_equal(token, word);
}

int is_blank_line(const char *line) {
    size_t index = 0;
    while (line[index] != '\0') {
        if (!isspace((unsigned char)line[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
