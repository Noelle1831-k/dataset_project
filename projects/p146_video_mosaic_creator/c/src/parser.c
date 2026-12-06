#include "app.h"
#include <ctype.h>

void err_clear(Err *err) {
    err->code[0] = '\0';
}

int fail(Err *err, const char *code) {
    size_t length = strlen(code);
    if (length >= sizeof(err->code)) {
        length = sizeof(err->code) - 1;
    }
    memcpy(err->code, code, length);
    err->code[length] = '\0';
    return 0;
}

int tokenize_line(const char *line, TokenList *tokens) {
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count >= TOKEN_COUNT) {
            return 0;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_LEN - 1) {
                return 0;
            }
            tokens->words[tokens->count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens->words[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return 1;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int check_id(const char *text, Err *err) {
    if (!valid_id(text)) {
        return fail(err, "ARGS");
    }
    return 1;
}

int parse_integer(const char *text, int low, int high, int *out, Err *err) {
    size_t length = strlen(text);
    if (length == 0) {
        return fail(err, "ARGS");
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (index >= length) {
        return fail(err, "ARGS");
    }
    long long value = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return fail(err, "ARGS");
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000000LL) {
            return fail(err, "ARGS");
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return fail(err, "RANGE");
    }
    *out = (int)value;
    return 1;
}

int expect_argc(const TokenList *tokens, int expected, Err *err) {
    if (tokens->count - 1 != expected) {
        return fail(err, "SYNTAX");
    }
    return 1;
}
