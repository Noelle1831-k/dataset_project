#include "app.h"

#include <ctype.h>

const char *status_name(Status code) {
    switch (code) {
        case ST_OK:
            return "OK";
        case ST_NO_INIT:
            return "NO_INIT";
        case ST_BAD_ARGS:
            return "BAD_ARGS";
        case ST_RANGE:
            return "RANGE";
        case ST_GIVEN:
            return "GIVEN";
        case ST_CONFLICT:
            return "CONFLICT";
        case ST_EMPTY:
            return "EMPTY";
        case ST_COMPLETE:
            return "COMPLETE";
        case ST_NO_SOLUTION:
            return "NO_SOLUTION";
        case ST_BAD_PUZZLE:
            return "BAD_PUZZLE";
        case ST_INIT_CONFLICT:
            return "INIT_CONFLICT";
    }
    return "UNKNOWN";
}

bool parse_integer(const char *token, int *out) {
    if (token == NULL || out == NULL) {
        return false;
    }
    const char *cursor = token;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    int sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor += 1;
    } else if (*cursor == '+') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        value = value * 10 + (*cursor - '0');
        if (value > 2147483647LL) {
            return false;
        }
        cursor += 1;
    }
    *out = (int)(sign * (int)value);
    return true;
}

bool parse_bounded(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parse_integer(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_coord(const char *token, int *out) {
    return parse_bounded(token, 1, 9, out);
}

bool parse_symbol(const char *token, int *out) {
    return parse_bounded(token, 1, 9, out);
}

int split_line(char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int length = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        if (isspace((unsigned char)*cursor)) {
            if (length > 0) {
                if (count >= max_tokens) {
                    return count;
                }
                tokens[count][length] = '\0';
                count += 1;
                length = 0;
            }
        } else if (count < max_tokens && length < TOKEN_LEN - 1) {
            tokens[count][length] = *cursor;
            length += 1;
        }
        cursor += 1;
    }
    if (length > 0 && count < max_tokens) {
        int stored = length;
        if (stored > TOKEN_LEN - 1) {
            stored = TOKEN_LEN - 1;
        }
        tokens[count][stored] = '\0';
        count += 1;
    }
    return count;
}

void command_upper(char *text) {
    if (text == NULL) {
        return;
    }
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}
