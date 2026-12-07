#include "common.h"

void lex_tokenize(const char *line, TokenList *tokens) {
    const char *cursor = line;
    tokens->count = 0;
    tokens->overflow = false;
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
        if (tokens->count >= MAX_TOKEN_COUNT || length >= MAX_TOKEN_LENGTH) {
            tokens->overflow = true;
            continue;
        }
        memcpy(tokens->items[tokens->count], start, length);
        tokens->items[tokens->count][length] = '\0';
        tokens->count++;
    }
}

bool lex_parse_fields(const TokenList *tokens, FieldMap *fields) {
    fields->count = 0;
    fields->syntax_ok = !tokens->overflow;
    if (!fields->syntax_ok) {
        return false;
    }
    for (size_t index = 0; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0') {
            fields->syntax_ok = false;
            return false;
        }
        size_t key_length = (size_t)(split - token);
        if (key_length >= sizeof(fields->items[0].key) || fields->count >= MAX_FIELDS) {
            fields->syntax_ok = false;
            return false;
        }
        for (int prior = 0; prior < fields->count; prior++) {
            if (strlen(fields->items[prior].key) == key_length &&
                strncmp(fields->items[prior].key, token, key_length) == 0) {
                fields->syntax_ok = false;
                return false;
            }
        }
        Field *slot = &fields->items[fields->count];
        memcpy(slot->key, token, key_length);
        slot->key[key_length] = '\0';
        memcpy(slot->value, split + 1, strlen(split + 1) + 1);
        fields->count++;
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    int64_t magnitude = 0;
    for (; text[index] != '\0'; index++) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int64_t digit = (int64_t)(ch - '0');
        if (magnitude > (INT64_MAX - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    *value = negative ? -magnitude : magnitude;
    return true;
}

bool lex_parse_bounded(const char *text, int64_t low, int64_t high, int64_t *value) {
    int64_t parsed = 0;
    if (!lex_parse_int(text, &parsed) || parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_valid_ident(const char *text, size_t limit) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(upper || lower || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

const char *lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
    return text;
}

bool fm_has(const FieldMap *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *fm_get(const FieldMap *fields, const char *key, const char *fallback) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return fallback;
}

bool lex_only_fields(const FieldMap *fields, const char **allowed, size_t count) {
    for (int index = 0; index < fields->count; index++) {
        bool found = false;
        for (size_t check = 0; check < count; check++) {
            if (strcmp(fields->items[index].key, allowed[check]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_exact_fields(const FieldMap *fields, const char **allowed, size_t count) {
    return lex_only_fields(fields, allowed, count) && (size_t)fields->count == count;
}
