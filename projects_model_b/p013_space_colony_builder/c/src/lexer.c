#include "common.h"

StatusCode lex_tokenize(const char *line, LexLine *out) {
    const char *cursor = line;
    out->n = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->n >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length >= TOKEN_CAP) {
            return ST_BAD_ARG;
        }
        memcpy(out->tokens[out->n], start, length);
        out->tokens[out->n][length] = '\0';
        out->n++;
    }
    return ST_OK;
}

void lex_upper(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

void lex_lower(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

bool lex_valid_ident(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 31) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < length; i++) {
        char ch = token[i];
        bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool lex_integer(const char *token, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (ch < '0' || ch > '9') {
            return false;
        }
        int64_t digit = ch - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_command_known(const char *command) {
    static const char *commands[] = {
        "FOUND", "BUILD", "ADVANCE", "DEMOLISH", "STATUS", "RANK", "UNDO", "EXIT", "QUIT"};
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        if (strcmp(command, commands[i]) == 0) {
            return true;
        }
    }
    return false;
}
