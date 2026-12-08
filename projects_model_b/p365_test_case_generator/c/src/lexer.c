#include "common.h"

const char *st_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_SYNTAX: return "SYNTAX";
        default: return "OK";
    }
}

static bool key_valid(const char *key) {
    size_t length = strlen(key);
    if (length == 0 || length > 12) return false;
    for (size_t index = 0; index < length; ++index) {
        char ch = key[index];
        if (!(islower((unsigned char)ch) || ch == '_')) return false;
    }
    return true;
}

StatusCode lex_parse(const char *line, Parsed *out, bool *present) {
    *present = false;
    out->field_count = 0;
    out->command[0] = '\0';
    char buffer[4096];
    if (strlen(line) >= sizeof(buffer)) return ST_SYNTAX;
    strcpy(buffer, line);
    char *cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0') return ST_OK;
    size_t command_length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (command_length + 1 >= sizeof(out->command) || *cursor == '=') return ST_SYNTAX;
        out->command[command_length++] = *cursor++;
    }
    out->command[command_length] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        size_t token_length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (token_length + 1 >= sizeof(buffer)) return ST_SYNTAX;
            buffer[token_length++] = *cursor++;
            if (token_length >= 128) return ST_SYNTAX;
        }
        buffer[token_length] = '\0';
        char *equals = strchr(buffer, '=');
        if (equals == NULL || equals == buffer || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        *equals = '\0';
        char *value = equals + 1;
        if (!key_valid(buffer) || *value == '\0' || out->field_count >= 12) return ST_SYNTAX;
        for (size_t index = 0; index < out->field_count; ++index) {
            if (strcmp(out->fields[index].key, buffer) == 0) return ST_SYNTAX;
        }
        if (strlen(value) >= sizeof(out->fields[0].value)) return ST_SYNTAX;
        strcpy(out->fields[out->field_count].key, buffer);
        strcpy(out->fields[out->field_count].value, value);
        out->field_count++;
    }
    *present = true;
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(raw);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)raw[index])) return ST_BAD_ARG;
    }
    int64_t value = (int64_t)strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *raw, char out[17]) {
    size_t length = strlen(raw);
    if (length == 0 || length > 16) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (size_t index = 0; index < parsed->field_count; ++index) {
        if (strcmp(parsed->fields[index].key, key) == 0) return parsed->fields[index].value;
    }
    return NULL;
}

StatusCode lex_require_exact(const Parsed *parsed, const char *const *keys, size_t count) {
    if (parsed->field_count != count) return ST_SYNTAX;
    for (size_t index = 0; index < count; ++index) {
        if (lex_get(parsed, keys[index]) == NULL) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_require_subset(const Parsed *parsed, const char *const *keys, size_t count) {
    for (size_t index = 0; index < parsed->field_count; ++index) {
        bool found = false;
        for (size_t key = 0; key < count; ++key) {
            if (strcmp(parsed->fields[index].key, keys[key]) == 0) found = true;
        }
        if (!found) return ST_SYNTAX;
    }
    return ST_OK;
}
