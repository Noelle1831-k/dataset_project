#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int length = 0;
    char current[TOKEN_MAX];
    for (int i = 0; line[i] != '\0'; i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (length > 0 && count < max_tokens) {
                current[length] = '\0';
                snprintf(tokens[count], TOKEN_MAX, "%s", current);
                count += 1;
                length = 0;
            }
        } else if (length < TOKEN_MAX - 1) {
            current[length] = ch;
            length += 1;
        }
    }
    if (length > 0 && count < max_tokens) {
        current[length] = '\0';
        snprintf(tokens[count], TOKEN_MAX, "%s", current);
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
        if (text[1] == '\0') {
            return false;
        }
    }
    long long value = 0;
    for (int i = start; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
    }
    if (negative) {
        value = -value;
    }
    *out = (int)value;
    return true;
}

bool is_identifier(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_name(const char *text) {
    if (!is_identifier(text)) {
        return false;
    }
    if (text[0] >= '0' && text[0] <= '9') {
        return false;
    }
    return true;
}

bool expect_tokens(int count, int minimum, int maximum) {
    return count >= minimum && count <= maximum;
}
