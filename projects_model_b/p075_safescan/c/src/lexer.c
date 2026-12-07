#include "common.h"

static bool lex_is_gap(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

bool lex_blank(const char *line) {
    size_t index = 0;
    while (line[index] != '\0') {
        if (!lex_is_gap(line[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool lex_split(const char *line, LexLine *out) {
    out->valid = false;
    out->argc = 0;
    out->verb[0] = '\0';
    size_t length = strlen(line);
    size_t begin = 0;
    size_t end = length;
    while (begin < end && lex_is_gap(line[begin])) {
        begin += 1;
    }
    while (end > begin && lex_is_gap(line[end - 1])) {
        end -= 1;
    }
    if (begin >= end || end - begin > SC_TOKEN_MAX) {
        return false;
    }
    char tokens[SC_TOKEN_SLOTS][SC_TOKEN_MAX + 1];
    int count = 0;
    size_t cursor = begin;
    while (cursor < end) {
        size_t stop = cursor;
        while (stop < end && !lex_is_gap(line[stop])) {
            stop += 1;
        }
        if (count >= SC_TOKEN_SLOTS) {
            return false;
        }
        size_t span = stop - cursor;
        memcpy(tokens[count], line + cursor, span);
        tokens[count][span] = '\0';
        count += 1;
        cursor = stop;
        while (cursor < end && lex_is_gap(line[cursor])) {
            cursor += 1;
        }
    }
    if (count == 0) {
        return false;
    }
    for (size_t index = 0; tokens[0][index] != '\0'; index += 1) {
        out->verb[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    out->verb[strlen(tokens[0])] = '\0';
    for (int index = 1; index < count; index += 1) {
        strcpy(out->args[out->argc], tokens[index]);
        out->argc += 1;
    }
    out->valid = true;
    return true;
}

bool lex_uint(const char *token, int64_t low, int64_t high, int64_t *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '-') {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+') {
        start = 1;
        if (token[1] == '\0') {
            return false;
        }
    }
    const char *digits = token + start;
    size_t length = strlen(digits);
    if (length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isdigit((unsigned char)digits[index])) {
            return false;
        }
    }
    if (length > 1 && digits[0] == '0') {
        return false;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; index += 1) {
        value = value * 10 + (int64_t)(digits[index] - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *token, char *out) {
    size_t length = strlen(token);
    if (length < 1 || length > SC_ID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char code = (unsigned char)token[index];
        if (code >= 128 || !isalnum(code)) {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_path(const char *token, char *out) {
    size_t length = strlen(token);
    if (length < 1 || length > SC_PATH_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char code = token[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_mode(const char *token, const char *const *allowed, int count, char *out) {
    size_t length = strlen(token);
    if (length == 0 || length > SC_ID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        out[index] = (char)tolower((unsigned char)token[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < count; index += 1) {
        if (strcmp(out, allowed[index]) == 0) {
            return true;
        }
    }
    return false;
}
