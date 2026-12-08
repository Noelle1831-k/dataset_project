#include "common.h"

int lex_tokenize(const char *line, TokenList *tokens) {
    tokens->count = 0;
    char buffer[TOKEN_LEN];
    int length = 0;
    for (const char *cursor = line; ; ++cursor) {
        const int ch = (unsigned char)*cursor;
        if (ch == '\0' || isspace(ch)) {
            if (length > 0) {
                if (tokens->count >= MAX_TOKENS) return 0;
                buffer[length] = '\0';
                strcpy(tokens->items[tokens->count], buffer);
                tokens->count += 1;
                length = 0;
            }
            if (ch == '\0') break;
        } else if (length < TOKEN_LEN - 1) {
            buffer[length++] = (char)ch;
        } else {
            return 0;
        }
    }
    return tokens->count;
}

bool lex_decode_fields(const TokenList *tokens, const char *const *allowed,
                       int allowed_count, FieldMap *fields) {
    fields->count = 0;
    for (int i = 0; i < tokens->count; ++i) {
        const char *token = tokens->items[i];
        const char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') return false;
        const size_t key_length = (size_t)(equal - token);
        if (key_length == 0 || key_length >= 16) return false;
        char key[16];
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        bool permitted = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(key, allowed[j]) == 0) permitted = true;
        }
        if (!permitted || fields->count >= FIELD_CAP) return false;
        for (int j = 0; j < fields->count; ++j) {
            if (strcmp(fields->items[j].key, key) == 0) return false;
        }
        const char *value = equal + 1;
        if (strlen(value) >= TOKEN_LEN) return false;
        strcpy(fields->items[fields->count].key, key);
        strcpy(fields->items[fields->count].value, value);
        fields->count += 1;
    }
    return true;
}

const char *lex_get(const FieldMap *fields, const char *key) {
    for (int i = 0; i < fields->count; ++i) {
        if (strcmp(fields->items[i].key, key) == 0) return fields->items[i].value;
    }
    return NULL;
}

bool lex_require(const FieldMap *fields, const char *const *keys, int count) {
    for (int i = 0; i < count; ++i) {
        if (lex_get(fields, keys[i]) == NULL) return false;
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') return false;
    int64_t value = 0;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return false;
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > high) return false;
    }
    if (value < low) return false;
    *out = value;
    return true;
}

bool lex_decode_id(const char *text, char *out) {
    if (text == NULL || text[0] == '\0') return false;
    const size_t length = strlen(text);
    if (length >= ID_LEN) return false;
    if (!isalnum((unsigned char)text[0])) return false;
    for (size_t i = 0; i < length; ++i) {
        const char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
    }
    strcpy(out, text);
    return true;
}

bool lex_decode_choice(const char *text, const char *const *choices, int count,
                       char *out, size_t capacity) {
    if (text == NULL || strlen(text) >= capacity) return false;
    for (int i = 0; i < count; ++i) {
        if (strcmp(text, choices[i]) == 0) {
            strcpy(out, text);
            return true;
        }
    }
    return false;
}
