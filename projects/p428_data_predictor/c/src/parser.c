#include "app.h"

#include <ctype.h>
#include <errno.h>

int tokenize_line(const char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_SIZE - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int_bounded(const char *text, long long low, long long high,
                       long long *value) {
    char *end = NULL;
    errno = 0;
    long long parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || errno != 0) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, ID_MIN, ID_MAX, &parsed)) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_value(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, VALUE_MIN, VALUE_MAX, &parsed)) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_k(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, 1, 1000, &parsed)) {
        return false;
    }
    *value = (int)parsed;
    return true;
}
