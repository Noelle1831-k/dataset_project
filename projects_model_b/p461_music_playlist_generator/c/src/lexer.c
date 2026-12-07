#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
        case ST_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}

bool lex_has(const LexLine *line, const char *key) {
    int index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const LexLine *line, const char *key) {
    int index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

bool lex_blank(const char *text) {
    const char *cursor = text;
    while (*cursor != '\0') {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
        ++cursor;
    }
    return true;
}

StatusCode lex_parse(const char *text, LexLine *out) {
    const char *cursor = text;
    size_t length;
    char token[LEX_VALUE_CAP + LEX_KEY_CAP];
    out->count = 0;
    out->command[0] = '\0';
    while (isspace((unsigned char)*cursor)) ++cursor;
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= LEX_COMMAND_CAP) return ST_SYNTAX;
        out->command[length++] = *cursor++;
    }
    out->command[length] = '\0';
    while (*cursor != '\0') {
        while (isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) return ST_SYNTAX;
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0') return ST_SYNTAX;
        *split = '\0';
        if (strlen(token) >= LEX_KEY_CAP || strlen(split + 1) >= LEX_VALUE_CAP) {
            return ST_SYNTAX;
        }
        if (lex_has(out, token) || out->count >= LEX_MAX_FIELDS) return ST_SYNTAX;
        strcpy(out->keys[out->count], token);
        strcpy(out->values[out->count], split + 1);
        out->count += 1;
    }
    return ST_OK;
}

StatusCode lex_enforce(const LexLine *line, const char *const *allowed, int allowed_count,
                       const char *const *required, int required_count) {
    int index;
    int check;
    for (index = 0; index < line->count; ++index) {
        bool found = false;
        for (check = 0; check < allowed_count; ++check) {
            if (strcmp(line->keys[index], allowed[check]) == 0) found = true;
        }
        if (!found) return ST_SYNTAX;
    }
    for (index = 0; index < required_count; ++index) {
        if (!lex_has(line, required[index])) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_int(const LexLine *line, const char *key, int64_t low, int64_t high,
                   bool required, int64_t *out) {
    const char *value = lex_get(line, key);
    const char *cursor;
    int64_t result = 0;
    bool negative = false;
    if (value == NULL) return required ? ST_SYNTAX : ST_OK;
    cursor = value;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0') return ST_SYNTAX;
    while (*cursor != '\0') {
        int digit;
        if (*cursor < '0' || *cursor > '9') return ST_SYNTAX;
        digit = *cursor - '0';
        if (result > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        result = result * 10 + digit;
        ++cursor;
    }
    if (negative) result = -result;
    if (result < low || result > high) return ST_BAD_ARG;
    *out = result;
    return ST_OK;
}

StatusCode lex_text(const LexLine *line, const char *key, bool required,
                    char *out, size_t capacity) {
    const char *value = lex_get(line, key);
    if (value == NULL) return required ? ST_SYNTAX : ST_OK;
    if (*value == '\0' || strchr(value, '|') != NULL || strchr(value, '=') != NULL) {
        return ST_BAD_ARG;
    }
    if (strlen(value) >= capacity) return ST_BAD_ARG;
    strcpy(out, value);
    return ST_OK;
}
