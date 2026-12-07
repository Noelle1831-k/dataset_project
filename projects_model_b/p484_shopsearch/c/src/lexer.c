#include "common.h"

StatusCode lex_tokenize(const char *line, Tokens *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= LEX_MAX_TOKENS) {
            return ST_SYNTAX;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= LEX_TOKEN_CAP) {
                return ST_SYNTAX;
            }
            out->items[out->count][length++] = *cursor++;
        }
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_word(const char *text, size_t maximum, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length > maximum || length + 1 > cap) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return ST_SYNTAX;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index++;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; text[index] != '\0'; index++) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        int digit = ch - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

static void lex_lower_copy(const char *source, char *dest, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        dest[index] = (char)tolower((unsigned char)source[index]);
        index++;
    }
    dest[index] = '\0';
}

StatusCode lex_parse_enum(const char *text, const char *const *allowed,
                         size_t count, char *out, size_t cap) {
    char lowered[LEX_TOKEN_CAP];
    lex_lower_copy(text, lowered, sizeof(lowered));
    for (size_t index = 0; index < count; index++) {
        if (strcmp(lowered, allowed[index]) == 0) {
            lex_lower_copy(text, out, cap);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_parse_option(const char *token, const char *const *allowed,
                           size_t count, char *key, size_t key_cap,
                           char *value, size_t value_cap) {
    const char *split = strchr(token, '=');
    if (split == NULL) {
        return ST_SYNTAX;
    }
    size_t key_len = (size_t)(split - token);
    size_t value_len = strlen(split + 1);
    if (key_len == 0 || value_len == 0 || key_len + 1 > key_cap || value_len + 1 > value_cap) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < key_len; index++) {
        key[index] = (char)tolower((unsigned char)token[index]);
    }
    key[key_len] = '\0';
    memcpy(value, split + 1, value_len + 1);
    for (size_t index = 0; index < count; index++) {
        if (strcmp(key, allowed[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_SYNTAX;
}
