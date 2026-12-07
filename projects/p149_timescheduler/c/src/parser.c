#include "app.h"

#include <ctype.h>

bool tokenize_line(const char *line, char tokens[MAX_TOKENS][TOKEN_MAX],
                   int *count) {
    const char *cursor = line;
    int total = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_MAX - 1) {
                tokens[total][length] = *cursor;
            }
            length += 1;
            cursor += 1;
        }
        if (length > TOKEN_MAX - 1) {
            length = TOKEN_MAX - 1;
        }
        tokens[total][length] = '\0';
        total += 1;
        if (total >= MAX_TOKENS) {
            break;
        }
    }
    *count = total;
    return total > 0;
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
    long long parsed = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2000000000LL) {
            parsed = 2000000000LL;
        }
        index += 1;
    }
    *value = parsed * sign;
    return true;
}

bool parse_uint(const char *text, long long low, long long high,
                long long *value) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_title(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char code = (unsigned char)text[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool valid_add_args(char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    if (count != 6) {
        return false;
    }
    if (!valid_id(tokens[1]) || !valid_title(tokens[2])) {
        return false;
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!parse_uint(tokens[3], 1, 5, &priority)) {
        return false;
    }
    if (!parse_uint(tokens[4], 1, 1440, &duration)) {
        return false;
    }
    if (!parse_uint(tokens[5], 0, 100000, &deadline)) {
        return false;
    }
    return true;
}

bool parse_window(char tokens[MAX_TOKENS][TOKEN_MAX], int count, int *start,
                  int *end) {
    if (count != 3) {
        return false;
    }
    long long first = 0;
    long long last = 0;
    if (!parse_uint(tokens[1], 0, 1440, &first)) {
        return false;
    }
    if (!parse_uint(tokens[2], 0, 1440, &last)) {
        return false;
    }
    if (first >= last) {
        return false;
    }
    *start = (int)first;
    *end = (int)last;
    return true;
}
