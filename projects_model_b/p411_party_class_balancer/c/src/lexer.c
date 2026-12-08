#include "common.h"

void lex_split(const char *raw, TokenList *tokens) {
    tokens->count = 0;
    tokens->malformed = 0;
    const char *cursor = raw;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (tokens->count < MAX_TOKENS) {
            size_t copy_length = length;
            if (copy_length >= MAX_TOKEN_TEXT) {
                copy_length = MAX_TOKEN_TEXT - 1;
                tokens->malformed = 1;
            }
            memcpy(tokens->parts[tokens->count], start, copy_length);
            tokens->parts[tokens->count][copy_length] = '\0';
            tokens->count++;
        } else {
            tokens->malformed = 1;
        }
    }
}

bool lex_valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)token[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 11) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        start = 1;
    } else if (token[0] == '+') {
        return false;
    }
    if (start >= length || length - start > 10) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; i < length; i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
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

void lex_command(const TokenList *tokens, char *out, size_t capacity) {
    if (tokens->count == 0 || capacity == 0) {
        out[0] = '\0';
        return;
    }
    size_t i = 0;
    while (tokens->parts[0][i] != '\0' && i + 1 < capacity) {
        out[i] = (char)toupper((unsigned char)tokens->parts[0][i]);
        i++;
    }
    out[i] = '\0';
}

bool lex_token_count(const TokenList *tokens, int expected) {
    return tokens->malformed == 0 && tokens->count == expected;
}

void lex_lower(const char *value, char *out, size_t capacity) {
    size_t i = 0;
    while (value[i] != '\0' && i + 1 < capacity) {
        out[i] = (char)tolower((unsigned char)value[i]);
        i++;
    }
    out[i] = '\0';
}
