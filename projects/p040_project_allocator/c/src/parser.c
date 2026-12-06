#include "app.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = &line[index];
        count += 1;
        while (index < length && !is_space_char(line[index])) {
            index += 1;
        }
        if (index < length) {
            line[index] = '\0';
            index += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long limit = negative ? 2147483648LL : 2147483647LL;
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > limit) {
            return false;
        }
        index += 1;
    }
    *out = negative ? -value : value;
    return true;
}

bool parse_positive(const char *text, int *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value <= 0) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_non_negative(const char *text, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value < 0) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_ident(const char *text, char *out) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length >= ID_LEN) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        bool low = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!low && !digit && ch != '_') {
            return false;
        }
        index += 1;
    }
    memcpy(out, text, length);
    out[length] = '\0';
    return true;
}

bool parse_priority(const char *text, int *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value < 1 || value > 5) {
        return false;
    }
    *out = (int)value;
    return true;
}
