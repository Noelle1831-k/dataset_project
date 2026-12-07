#include "common.h"

static bool ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

int lex_tokenize(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            return 0;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length == 0 || length >= MAX_TOKEN_LEN) {
            return 0;
        }
        memcpy(out->tokens[out->count].text, start, length);
        out->tokens[out->count].text[length] = '\0';
        out->count++;
    }
    return 1;
}

int lex_decode_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN || !ascii_alnum(text[0])) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!(ascii_alnum(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    memcpy(out, text, length + 1);
    return 1;
}

int lex_decode_uint(const char *text, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 9) {
        return 0;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        value = value * 10 + (text[index] - '0');
    }
    *out = value;
    return 1;
}

int lex_parse_fields(const TokenList *tokens, int start, Fields *out) {
    out->count = 0;
    for (int index = start; index < tokens->count; index++) {
        const char *token = tokens->tokens[index].text;
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return 0;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= MAX_KEY_LEN || value_length >= MAX_VALUE_LEN ||
            out->count >= MAX_FIELDS) {
            return 0;
        }
        memcpy(out->keys[out->count], token, key_length);
        out->keys[out->count][key_length] = '\0';
        for (int prior = 0; prior < out->count; prior++) {
            if (strcmp(out->keys[prior], out->keys[out->count]) == 0) {
                return 0;
            }
        }
        memcpy(out->values[out->count], equals + 1, value_length + 1);
        out->count++;
    }
    return 1;
}

const char *lex_value(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->values[index];
        }
    }
    return NULL;
}

int lex_fields_only(const Fields *fields, const char *const *required,
                    int required_count, const char *const *optional,
                    int optional_count) {
    for (int index = 0; index < fields->count; index++) {
        bool allowed = false;
        for (int req = 0; req < required_count; req++) {
            if (strcmp(fields->keys[index], required[req]) == 0) {
                allowed = true;
            }
        }
        for (int opt = 0; opt < optional_count; opt++) {
            if (strcmp(fields->keys[index], optional[opt]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return 0;
        }
    }
    for (int req = 0; req < required_count; req++) {
        if (lex_value(fields, required[req]) == NULL) {
            return 0;
        }
    }
    return 1;
}
