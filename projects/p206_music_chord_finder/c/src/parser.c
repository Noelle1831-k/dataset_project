#include "app.h"

#include <ctype.h>

static const char *QUALITIES[] = {
    "maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7"
};

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0' || *cursor == '#') {
        return 0;
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
    }
    return count;
}

bool is_identifier(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)token[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_int_strict(const char *token, int *value) {
    size_t length = strlen(token);
    size_t begin = 0;
    if (length == 0) {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        begin = 1;
    }
    if (begin >= length || length - begin > 10) {
        return false;
    }
    for (size_t i = begin; i < length; ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    long long amount = 0;
    for (size_t i = begin; i < length; ++i) {
        amount = amount * 10 + (token[i] - '0');
    }
    if (token[0] == '-') {
        amount = -amount;
    }
    if (amount < -2147483647LL || amount > 2147483647LL) {
        return false;
    }
    *value = (int)amount;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int quality_index(const char *name) {
    for (int i = 0; i < 8; ++i) {
        if (strcmp(QUALITIES[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

int parse_pitch_classes(const char *token, int *pitches) {
    const char *cursor = token;
    int count = 0;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length == 0 || length > 31 || count >= 6) {
            return -1;
        }
        char field[32];
        memcpy(field, cursor, length);
        field[length] = '\0';
        int value = 0;
        if (!parse_int_strict(field, &value) || !in_range(value, 0, 11)) {
            return -1;
        }
        for (int i = 0; i < count; ++i) {
            if (pitches[i] == value) {
                return -1;
            }
        }
        pitches[count] = value;
        count += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    return count;
}

void upper_in_place(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}
