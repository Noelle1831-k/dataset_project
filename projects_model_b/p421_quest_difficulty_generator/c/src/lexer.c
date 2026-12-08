#include "common.h"

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE";
        default: return "UNKNOWN_CMD";
    }
}

static bool lex_key_ok(const char *key, size_t length) {
    if (length == 0 || key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (size_t index = 1; index < length; ++index) {
        char ch = key[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    const char *cursor = line;
    out->command[0] = '\0';
    out->count = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    size_t length = (size_t)(cursor - start);
    if (length == 0 || length >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    memcpy(out->command, start, length);
    out->command[length] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        length = (size_t)(cursor - start);
        const char *equals = NULL;
        size_t equals_count = 0;
        for (size_t index = 0; index < length; ++index) {
            if (start[index] == '=') {
                equals = start + index;
                ++equals_count;
            }
        }
        if (equals_count != 1 || out->count >= LEX_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - start);
        size_t value_length = length - key_length - 1;
        if (key_length == 0 || key_length >= LEX_MAX_KEY || value_length == 0 ||
            value_length >= LEX_MAX_VALUE || !lex_key_ok(start, key_length)) {
            return ST_SYNTAX;
        }
        Field *field = &out->fields[out->count];
        memcpy(field->key, start, key_length);
        field->key[key_length] = '\0';
        memcpy(field->value, equals + 1, value_length);
        field->value[value_length] = '\0';
        for (int prior = 0; prior < out->count; ++prior) {
            if (strcmp(out->fields[prior].key, field->key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_field_find(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return line->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(raw);
    size_t start = 0;
    if (length > 0 && (raw[0] == '+' || raw[0] == '-')) {
        start = 1;
    }
    if (start == length) {
        return ST_BAD_ARG;
    }
    for (size_t index = start; index < length; ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    int64_t value = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == raw || *end != '\0' || value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw, char *out) {
    size_t length = strlen(raw);
    if (length == 0 || length > LEX_MAX_ID) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_read_int(const ParsedLine *line, const char *key, int64_t low, int64_t high,
                        int64_t fallback, bool *present, int64_t *out) {
    const char *raw = lex_field_find(line, key);
    if (raw == NULL) {
        *present = false;
        *out = fallback;
        return ST_OK;
    }
    *present = true;
    return lex_parse_i64(raw, low, high, out);
}

StatusCode lex_require_keys(const ParsedLine *line, const char *const *allowed, int count) {
    for (int index = 0; index < line->count; ++index) {
        bool found = false;
        for (int key = 0; key < count; ++key) {
            if (strcmp(line->fields[index].key, allowed[key]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
