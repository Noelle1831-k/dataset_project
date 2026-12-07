#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_CMD: return "CMD";
        case ST_SYNTAX: return "SYNTAX";
        case ST_ARG: return "ARG";
        case ST_NUM: return "NUM";
        case ST_VALUE: return "VALUE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
    }
    return "ARG";
}

void lex_split(const char *line, char tokens[][MAX_TOKEN], int capacity, int *count) {
    int found = 0;
    const char *cursor = line;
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
        if (found < capacity) {
            if (length >= MAX_TOKEN) {
                length = MAX_TOKEN - 1;
            }
            memcpy(tokens[found], start, length);
            tokens[found][length] = '\0';
        }
        found++;
    }
    *count = found < capacity ? found : capacity;
}

StatusCode lex_parse_fields(const char tokens[][MAX_TOKEN], int count, Fields *fields) {
    fields->count = 0;
    for (int index = 0; index < count; index++) {
        const char *token = tokens[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL ||
            equals == token || *(equals + 1) == '\0') {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= MAX_KEY || value_length >= MAX_VALUE) {
            return ST_ARG;
        }
        for (int prior = 0; prior < fields->count; prior++) {
            if (strlen(fields->items[prior].key) == key_length &&
                strncmp(fields->items[prior].key, token, key_length) == 0) {
                return ST_ARG;
            }
        }
        Field *field = &fields->items[fields->count];
        memcpy(field->key, token, key_length);
        field->key[key_length] = '\0';
        memcpy(field->value, equals + 1, value_length + 1);
        fields->count++;
    }
    return ST_OK;
}

const char *fields_get(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return "";
}

bool fields_has(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || *raw == '\0') {
        return ST_NUM;
    }
    bool negative = raw[0] == '-';
    const char *digits = negative ? raw + 1 : raw;
    size_t length = strlen(digits);
    if (length == 0 || length > 12) {
        return ST_NUM;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isdigit((unsigned char)digits[index])) {
            return ST_NUM;
        }
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; index++) {
        value = value * 10 + (digits[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_NUM;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_enum(const char *raw, const char *const *allowed, int count,
                          char *out, size_t capacity) {
    for (int index = 0; index < count; index++) {
        if (strcmp(raw, allowed[index]) == 0) {
            if (strlen(raw) >= capacity) {
                return ST_VALUE;
            }
            strcpy(out, raw);
            return ST_OK;
        }
    }
    return ST_VALUE;
}

bool lex_chars_ok(const char *raw, const char *allowed) {
    for (const char *cursor = raw; *cursor != '\0'; cursor++) {
        if (strchr(allowed, *cursor) == NULL) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_id(const char *raw, char *out, size_t capacity) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > MAX_ID ||
        !lex_chars_ok(raw, "abcdefghijklmnopqrstuvwxyz0123456789_")) {
        return ST_VALUE;
    }
    if (strlen(raw) >= capacity) {
        return ST_VALUE;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_parse_folder(const char *raw, char *out, size_t capacity) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > MAX_FOLDER ||
        strcmp(raw, "all") == 0 ||
        !lex_chars_ok(raw, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        return ST_VALUE;
    }
    if (strlen(raw) >= capacity) {
        return ST_VALUE;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_parse_size(const char *raw, int64_t *out) {
    return lex_parse_int(raw, 0, INT64_C(1000000000), out);
}
