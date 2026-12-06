#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_integer(const char *text, long long *value) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[index] == '-') {
        negative = 1;
        index++;
    }
    if (index >= length) {
        return 0;
    }
    long long parsed = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        index++;
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

int valid_word(const char *text) {
    size_t length = strlen(text);
    if (length == 0) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
