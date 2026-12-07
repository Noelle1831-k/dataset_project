#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return false;
}

void parse_tokens(const char *line, Tokens *tokens) {
    int count = 0;
    int length = 0;
    char current[TOKEN_LENGTH];
    size_t index = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (is_space_char(ch)) {
            if (length > 0 && count < TOKEN_LIMIT) {
                current[length] = '\0';
                strcpy(tokens->items[count], current);
                count += 1;
                length = 0;
            }
        } else if (length < TOKEN_LENGTH - 1) {
            current[length] = ch;
            length += 1;
        }
        index += 1;
    }
    if (length > 0 && count < TOKEN_LIMIT) {
        current[length] = '\0';
        strcpy(tokens->items[count], current);
        count += 1;
    }
    tokens->count = count;
}

bool parse_is_id(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > ID_LIMIT) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = value[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (i == 0) {
            if (!alpha && !digit) {
                return false;
            }
        } else if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_ranged(const char *text, int low, int high, int *value,
                  bool allow_negative) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        if (!allow_negative) {
            return false;
        }
        negative = true;
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    long long number = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 2147483647LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    *value = (int)number;
    return true;
}
