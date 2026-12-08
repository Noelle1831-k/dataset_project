#include "common.h"

bool lex_split(const char *line, InputLine *out) {
    const char *cursor = line;
    out->count = 0;
    out->blank = true;
    out->command[0] = '\0';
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
        if (length >= TOK_LEN || out->count >= TOK_MAX) {
            return false;
        }
        char token[TOK_LEN];
        memcpy(token, start, length);
        token[length] = '\0';
        if (out->blank) {
            for (size_t index = 0; index <= length; index++) {
                out->command[index] = (char)toupper((unsigned char)token[index]);
            }
            out->blank = false;
        } else {
            memcpy(out->tokens[out->count], token, length + 1);
            out->count++;
        }
    }
    return true;
}

bool lex_fields(const InputLine *input, FieldSet *fields) {
    fields->count = 0;
    for (int index = 0; index < input->count; index++) {
        const char *token = input->tokens[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return false;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len >= FIELD_KEY || strlen(equals + 1) >= FIELD_VAL || fields->count >= FIELD_MAX) {
            return false;
        }
        for (int old = 0; old < fields->count; old++) {
            if ((size_t)strlen(fields->items[old].key) == key_len &&
                strncmp(fields->items[old].key, token, key_len) == 0) {
                return false;
            }
        }
        memcpy(fields->items[fields->count].key, token, key_len);
        fields->items[fields->count].key[key_len] = '\0';
        memcpy(fields->items[fields->count].value, equals + 1, strlen(equals + 1) + 1);
        fields->count++;
    }
    return true;
}

const char *lex_field(const FieldSet *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

bool lex_exact(const FieldSet *fields, const char *const *wanted, int wanted_count) {
    if (fields->count != wanted_count) {
        return false;
    }
    for (int index = 0; index < wanted_count; index++) {
        if (lex_field(fields, wanted[index]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (size_t index = 0; raw[index] != '\0'; index++) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        int64_t digit = raw[index] - '0';
        if (value > (high - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_parse_word(const char *raw, char *out, size_t cap) {
    size_t length = raw == NULL ? 0 : strlen(raw);
    if (length == 0 || length >= cap || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isalnum((unsigned char)raw[index]) && raw[index] != '_') {
            return false;
        }
    }
    memcpy(out, raw, length + 1);
    return true;
}

const char *lex_status(StatusCode status) {
    if (status == ST_BAD_ARG) {
        return "BAD_ARG";
    }
    if (status == ST_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    return "OK";
}
