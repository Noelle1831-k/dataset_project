#include "app.h"

static const char *const KINDS[4] = {"LOGIC", "RIDDLE", "TRAP", "MAZE"};

int split_tokens(char *line, char **tok, int max) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tok[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *text, int *out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    const char *cursor = text;
    int sign = 1;
    if (*cursor == '+' || *cursor == '-') {
        if (*cursor == '-') {
            sign = -1;
        }
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long acc = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        acc = acc * 10 + (long long)(*cursor - '0');
        if (acc > 2000000000LL) {
            acc = 2000000000LL;
        }
        cursor += 1;
    }
    *out = (int)(sign * (int)acc);
    return 1;
}

int parse_int_range(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int kind_valid(const char *text) {
    int i = 0;
    while (i < 4) {
        if (strcmp(KINDS[i], text) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int parse_room(const char *text, int rooms, int *out) {
    return parse_int_range(text, 1, rooms, out);
}

int tok_arity(char **tok, int ntok, int expected) {
    (void)tok;
    return ntok == expected;
}

int ci_equal(const char *left, const char *right) {
    int i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        char a = left[i];
        char b = right[i];
        if (a >= 'a' && a <= 'z') {
            a = (char)(a - 32);
        }
        if (b >= 'a' && b <= 'z') {
            b = (char)(b - 32);
        }
        if (a != b) {
            return 0;
        }
        i += 1;
    }
    return left[i] == right[i];
}
