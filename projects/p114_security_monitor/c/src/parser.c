#include "app.h"
#include <ctype.h>
#include <limits.h>

int tokenize_line(char *line, Tokens *tokens) {
    int length = 0;
    char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0' && tokens->count < TOKEN_COUNT) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_LEN - 1) {
                tokens->text[tokens->count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens->text[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return tokens->count;
}

int parse_long_long(const char *token, long long low, long long high,
                    long long *value) {
    long long number = 0;
    int index = 0;
    int negative = 0;
    int digit = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-') {
        negative = 1;
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    while (token[index] != '\0') {
        char current = token[index];
        if (current < '0' || current > '9') {
            return 0;
        }
        digit = current - '0';
        if (number > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        number = number * 10 + digit;
        index += 1;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = number;
    return 1;
}

int valid_ident(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > MAX_IDENT) {
        return 0;
    }
    return 1;
}

int parse_action(const char *token, int *deny) {
    if (strcmp(token, "allow") == 0) {
        *deny = 0;
        return 1;
    }
    if (strcmp(token, "deny") == 0) {
        *deny = 1;
        return 1;
    }
    return 0;
}
