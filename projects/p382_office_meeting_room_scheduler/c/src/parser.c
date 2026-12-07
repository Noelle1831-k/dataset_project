#include "app.h"

#include <ctype.h>

int parser_tokenize(char *line, char **tokens, int maximum) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < maximum) {
            tokens[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

char *parser_command(char *token) {
    char *cursor = token;
    while (*cursor != '\0') {
        *cursor = (char)toupper((unsigned char)*cursor);
        cursor += 1;
    }
    return token;
}

int parse_uint(const char *token, long long *value) {
    const char *cursor = token;
    long long parsed = 0;
    if (*cursor == '+') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        long long digit = *cursor - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        parsed = parsed * 10 + digit;
        cursor += 1;
    }
    *value = parsed;
    return 1;
}

int parse_uint_args(char **tokens, int token_count, int count, int offset,
                    long long *values) {
    int index = 0;
    if (token_count != count + offset) {
        return 0;
    }
    while (index < count) {
        if (!parse_uint(tokens[offset + index], &values[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
