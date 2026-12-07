#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_NUMBER: return "NUMBER";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_CAPACITY: return "CAPACITY";
        case ST_FUNDS: return "FUNDS";
        case ST_ROLLBACK: return "ROLLBACK";
        case ST_STATE: return "STATE";
        case ST_COMMAND: return "COMMAND";
        default: return "OK";
    }
}

const char *lex_get(const LexRequest *request, const char *key) {
    int index;
    for (index = 0; index < request->field_count; ++index) {
        if (strcmp(request->keys[index], key) == 0) {
            return request->values[index];
        }
    }
    return NULL;
}

bool lex_has(const LexRequest *request, const char *key) {
    return lex_get(request, key) != NULL;
}

StatusCode lex_parse_line(const char *line, LexRequest *request) {
    const char *cursor = line;
    char token[96];
    request->field_count = 0;
    request->command[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= 20) {
            return ST_BAD_ARG;
        }
        request->command[length++] = (char)toupper((unsigned char)*cursor++);
    }
    request->command[length] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) {
                return ST_BAD_ARG;
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (request->field_count >= MAX_FIELDS) {
            return ST_BAD_ARG;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (equals == token || *(equals + 1) == '\0' ||
            strlen(token) >= MAX_KEY || strlen(equals + 1) >= MAX_VALUE) {
            return ST_BAD_ARG;
        }
        size_t key_index;
        for (key_index = 0; token[key_index] != '\0'; ++key_index) {
            token[key_index] = (char)tolower((unsigned char)token[key_index]);
        }
        if (lex_has(request, token)) {
            return ST_BAD_ARG;
        }
        int field = request->field_count;
        size_t index;
        for (index = 0; token[index] != '\0'; ++index) {
            request->keys[field][index] = (char)tolower((unsigned char)token[index]);
        }
        request->keys[field][index] = '\0';
        strcpy(request->values[field], equals + 1);
        request->field_count += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value) {
    if (text == NULL || *text == '\0') {
        return ST_NUMBER;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') {
        return ST_NUMBER;
    }
    int64_t magnitude = 0;
    size_t index;
    for (index = start; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_NUMBER;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > INT64_C(1000000000000000)) {
            return ST_RANGE;
        }
    }
    int64_t parsed = start == 1 ? -magnitude : magnitude;
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_validate(const LexRequest *request, const char *allowed[],
                        size_t allowed_count, const char *required[],
                        size_t required_count) {
    int field;
    size_t index;
    for (field = 0; field < request->field_count; ++field) {
        bool known = false;
        for (index = 0; index < allowed_count; ++index) {
            if (strcmp(request->keys[field], allowed[index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < required_count; ++index) {
        if (!lex_has(request, required[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
