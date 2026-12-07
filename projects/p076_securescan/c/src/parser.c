#include "app.h"

bool space_char(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n' || value == '\f' || value == '\v';
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && space_char(*cursor)) {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && !space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, long long low, long long high, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        value = value * 10 + (long long)(digit - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_name(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 24) {
        return false;
    }
    size_t index;
    for (index = 0; index < length; index += 1) {
        char value = token[index];
        bool letter = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        if (!letter && !digit && value != '.' && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool valid_kind(const char *token) {
    if (token == NULL) {
        return false;
    }
    return strcmp(token, "FILE") == 0 || strcmp(token, "APP") == 0;
}

bool valid_code(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return false;
    }
    size_t index;
    for (index = 0; index < length; index += 1) {
        char value = token[index];
        bool upper = value >= 'A' && value <= 'Z';
        bool digit = value >= '0' && value <= '9';
        if (!upper && !digit && value != '_') {
            return false;
        }
    }
    return true;
}
