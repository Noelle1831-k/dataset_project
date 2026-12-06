#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

void parser_tokenize(const char *line, TokenList *tokens) {
    size_t index = 0;
    size_t length = strlen(line);
    tokens->count = 0;
    while (index < length && tokens->count < MAX_TOKENS) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t stop = index;
        size_t copied = 0;
        while (stop < length && !is_space_char(line[stop])) {
            if (copied < MAX_TOKEN_LEN - 1) {
                tokens->items[tokens->count][copied] = line[stop];
                copied += 1;
            }
            stop += 1;
        }
        tokens->items[tokens->count][copied] = '\0';
        tokens->count += 1;
        index = stop;
    }
}

int parser_parse_int(const char *text, int *value) {
    size_t index = 0;
    int sign = 1;
    long long magnitude = 0;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483648LL) {
            return 0;
        }
        index += 1;
    }
    if (sign > 0 && magnitude > INT_MAX) {
        return 0;
    }
    *value = (int)(sign * magnitude);
    return 1;
}

int parser_parse_bounded(const char *text, int low, int high, int *value) {
    int parsed = 0;
    if (!parser_parse_int(text, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parser_parse_racer_id(const char *text, int *value) {
    return parser_parse_bounded(text, 1, 1000000, value);
}

int parser_require_count(const TokenList *tokens, int expected) {
    return tokens->count == expected;
}

int parser_valid_name(const char *name) {
    size_t length = strlen(name);
    if (length < 1 || length > MAX_NAME_LEN) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)name[index];
        if (!isalnum(ch) && ch != '_') {
            return 0;
        }
    }
    return 1;
}
