#include "app.h"

int split_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' ||
               *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        size_t length = (size_t)(cursor - start);
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (count >= max_tokens) {
            return max_tokens;
        }
        if (length >= TOKEN_SIZE) {
            strcpy(tokens[count], "!");
        } else {
            memcpy(tokens[count], start, length + 1);
        }
        count += 1;
    }
    return count;
}

bool parse_integer(const char *token, int low, int high, int *out) {
    int index = 0;
    int sign = 1;
    long long value = 0;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        value = value * 10 + (long long)(token[index] - '0');
        if (value > 100000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_power(const char *token, int *out) {
    return parse_integer(token, 1, 1000, out);
}

bool valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') ||
                      (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

void uppercase_copy(const char *source, char *dest, size_t size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dest[index] = ch;
        index += 1;
    }
    dest[index] = '\0';
}

bool exact_count(int count, int expected) {
    return count == expected;
}
