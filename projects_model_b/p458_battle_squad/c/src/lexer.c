#include "common.h"

const char *st_tag(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_MISSING: return "MISSING";
        case ST_VALUE: return "VALUE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_FULL: return "FULL";
        case ST_HISTORY: return "HISTORY";
        default: return "VALUE";
    }
}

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
        if (out->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= MAX_TOKEN) {
                return ST_SYNTAX;
            }
            out->items[out->count][length] = *cursor;
            length++;
            cursor++;
        }
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

bool lex_has(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->keys[i], key) == 0) {
            return fields->vals[i];
        }
    }
    return NULL;
}

StatusCode lex_parse_fields(const Tokens *tokens, int start, Fields *out) {
    out->count = 0;
    for (int i = start; i < tokens->count; i++) {
        const char *token = tokens->items[i];
        const char *mark = strchr(token, '=');
        if (mark == NULL || mark == token || mark[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(mark - token);
        if (key_length >= MAX_KEY || out->count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        for (size_t j = 0; j < key_length; j++) {
            out->keys[out->count][j] = (char)tolower((unsigned char)token[j]);
        }
        out->keys[out->count][key_length] = '\0';
        if (lex_has(out, out->keys[out->count])) {
            return ST_DUPLICATE;
        }
        size_t value_length = strlen(mark + 1);
        if (value_length >= MAX_VALUE) {
            return ST_SYNTAX;
        }
        memcpy(out->vals[out->count], mark + 1, value_length + 1);
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_require_keys(const Fields *fields, const char *allowed[], int allowed_count) {
    for (int i = 0; i < fields->count; i++) {
        bool found = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(fields->keys[i], allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_UNKNOWN;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int required, int64_t *out, int *present) {
    const char *raw = lex_get(fields, key);
    *present = 0;
    if (raw == NULL) {
        return required ? ST_MISSING : ST_OK;
    }
    const char *digits = raw;
    int negative = 0;
    if (*digits == '+' || *digits == '-') {
        negative = *digits == '-';
        digits++;
    }
    if (*digits == '\0') {
        return ST_VALUE;
    }
    uint64_t magnitude = 0;
    for (const char *p = digits; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return ST_VALUE;
        }
        uint64_t digit = (uint64_t)(*p - '0');
        if (magnitude > ((uint64_t)INT64_MAX - digit) / 10U) {
            return ST_VALUE;
        }
        magnitude = magnitude * 10U + digit;
    }
    int64_t value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (value < low || value > high) {
        return ST_VALUE;
    }
    *out = value;
    *present = 1;
    return ST_OK;
}

StatusCode lex_text(const Fields *fields, const char *key, size_t limit,
                    char *out, size_t capacity) {
    const char *value = lex_get(fields, key);
    if (value == NULL) {
        return ST_MISSING;
    }
    size_t length = strlen(value);
    if (length == 0 || length > limit || length + 1 > capacity) {
        return ST_VALUE;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = value[i];
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) {
            return ST_VALUE;
        }
    }
    memcpy(out, value, length + 1);
    return ST_OK;
}

StatusCode lex_id(const Fields *fields, char *out, size_t capacity) {
    return lex_text(fields, "id", 16, out, capacity);
}

StatusCode lex_role(const Fields *fields, int *out) {
    const char *value = lex_get(fields, "role");
    if (value == NULL) {
        return ST_MISSING;
    }
    *out = dom_role_from_text(value);
    return *out < 0 ? ST_VALUE : ST_OK;
}

void lex_upper(char *text) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}
