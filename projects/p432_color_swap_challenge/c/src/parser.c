#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>

void tokenize_line(const char *line, TokenList *tokens) {
    size_t i = 0;
    tokens->count = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t start = i;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t length = i - start;
        if (length == 0 || tokens->count >= MAX_TOKENS) {
            continue;
        }
        size_t copy = length;
        if (copy >= TOKEN_LEN) {
            copy = TOKEN_LEN - 1;
        }
        memcpy(tokens->items[tokens->count], line + start, copy);
        tokens->items[tokens->count][copy] = '\0';
        tokens->count += 1;
    }
}

bool parse_int_token(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    char *end = NULL;
    errno = 0;
    long parsed = strtol(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0') {
        return false;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

int parse_many_int_tokens(const TokenList *tokens, int *values, int capacity) {
    if (tokens->count > capacity) {
        return -1;
    }
    for (int i = 0; i < tokens->count; i += 1) {
        int value = 0;
        if (!parse_int_token(tokens->items[i], &value)) {
            return -1;
        }
        values[i] = value;
    }
    return tokens->count;
}

void upper_text(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}
