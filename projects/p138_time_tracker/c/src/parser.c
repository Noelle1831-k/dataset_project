#include "app.h"

void tokenize_line(char *line, char tokens[][TOKEN_LEN], int *count) {
    int found = 0;
    int index = 0;
    size_t length = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (length > 0 && found < MAX_TOKENS) {
                tokens[found][length] = '\0';
                found += 1;
                length = 0;
            }
        } else if (found < MAX_TOKENS && length < TOKEN_LEN - 1) {
            tokens[found][length] = ch;
            length += 1;
        }
        index += 1;
    }
    if (length > 0 && found < MAX_TOKENS) {
        tokens[found][length] = '\0';
        found += 1;
    }
    *count = found;
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 900000000000000LL) {
            return false;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    *out = sign * value;
    return true;
}

bool parse_range(const char *text, long long low, long long high,
                 long long *out, const char **error) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        *error = "ERR TYPE";
        return false;
    }
    if (value < low || value > high) {
        *error = "ERR RANGE";
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *text, int *out, const char **error) {
    long long value = 0;
    if (!parse_range(text, 1, MAX_TS, &value, error)) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool valid_name(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_NAME_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
