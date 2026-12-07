#include "common.h"

static bool lex_name_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool lex_valid_name(const char *text, size_t maximum) {
    size_t length;
    size_t index;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length > maximum) {
        return false;
    }
    for (index = 0; index < length; index++) {
        if (!lex_name_char(text[index])) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t start;
    size_t index;
    int64_t magnitude = 0;
    int64_t value;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') {
        return ST_BAD_ARG;
    }
    for (index = start; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    for (index = start; text[index] != '\0'; index++) {
        int digit = text[index] - '0';
        if (magnitude > 100000000000000000LL) {
            magnitude = 100000000000000001LL;
            break;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = start == 1 ? -magnitude : magnitude;
    if (value < low || value > high) {
        return ST_DOMAIN;
    }
    *out = value;
    return ST_OK;
}

bool lex_decode(char *line, Command *out) {
    char *cursor = line;
    size_t count = 0;
    out->argc = 0;
    out->command[0] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count == 0) {
            size_t length = 0;
            while (*cursor != '\0' && !isspace((unsigned char)*cursor) &&
                   length < sizeof(out->command) - 1) {
                out->command[length++] = (char)toupper((unsigned char)*cursor);
                cursor++;
            }
            out->command[length] = '\0';
            while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
                cursor++;
            }
        } else if (out->argc < ARG_LIMIT) {
            out->args[out->argc++] = cursor;
            while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
                cursor++;
            }
            if (*cursor != '\0') {
                *cursor = '\0';
                cursor++;
            }
        } else {
            while (*cursor != '\0') {
                cursor++;
            }
            break;
        }
        count++;
    }
    return out->command[0] != '\0';
}

size_t lex_arity(const Command *cmd) {
    return cmd->argc;
}
