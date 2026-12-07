#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

static void copy_token(char *dest, const char *start, size_t length) {
    if (length >= TOKEN_MAX) {
        length = TOKEN_MAX - 1;
    }
    size_t index = 0;
    while (index < length) {
        dest[index] = start[index];
        index += 1;
    }
    dest[length] = '\0';
}

void split_line(const char *line, char command[TOKEN_MAX], char args[][TOKEN_MAX], int *argc) {
    command[0] = '\0';
    *argc = 0;
    const char *cursor = line;
    while (*cursor != '\0' && is_space_char(*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !is_space_char(*cursor)) {
        cursor += 1;
    }
    copy_token(command, start, (size_t)(cursor - start));
    size_t index = 0;
    while (command[index] != '\0') {
        if (command[index] >= 'a' && command[index] <= 'z') {
            command[index] = (char)(command[index] - 32);
        }
        index += 1;
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*argc < MAX_ARGS) {
            copy_token(args[*argc], start, (size_t)(cursor - start));
        }
        *argc += 1;
    }
}

bool parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long magnitude = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        index += 1;
    }
    *value = magnitude * sign;
    return true;
}

bool is_word(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 20) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
        index += 1;
    }
    return true;
}

static bool parse_range(const char *text, int low, int high, int *value) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_id(const char *text, int *value) {
    return parse_range(text, 1, 1000000, value);
}

bool parse_score(const char *text, int *value) {
    return parse_range(text, 0, 1000, value);
}

bool parse_active(const char *text, int *value) {
    return parse_range(text, 0, 1, value);
}

bool parse_pct(const char *text, int *value) {
    return parse_range(text, 0, 200, value);
}
