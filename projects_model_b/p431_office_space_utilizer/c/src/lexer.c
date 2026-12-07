#include "common.h"

StatusCode lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int *count) {
    const char *cursor = line;
    int used = 0;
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
        if (length >= MAX_TOKEN || used >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        memcpy(tokens[used], start, length);
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_valid_identifier(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > MAX_IDENT) {
        return ST_BAD_ID;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = value[index];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return ST_BAD_ID;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_BAD_INT;
    }
    for (const char *scan = cursor; *scan != '\0'; scan++) {
        if (!isdigit((unsigned char)*scan)) {
            return ST_BAD_INT;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0') {
        return ST_BAD_INT;
    }
    (void)negative;
    if ((int64_t)parsed < low || (int64_t)parsed > high) {
        return ST_BAD_INT;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_parse_key_values(char tokens[][MAX_TOKEN], int start, int end,
                                KeyValue *fields, int *out_count) {
    int used = 0;
    for (int index = start; index < end; index++) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - tokens[index]);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || key_length > MAX_IDENT || value_length == 0 ||
            value_length > MAX_IDENT || used >= MAX_FIELDS) {
            return ST_BAD_FIELD;
        }
        for (int prior = 0; prior < used; prior++) {
            if (strncmp(fields[prior].key, tokens[index], key_length) == 0 &&
                fields[prior].key[key_length] == '\0') {
                return ST_BAD_FIELD;
            }
        }
        memcpy(fields[used].key, tokens[index], key_length);
        fields[used].key[key_length] = '\0';
        memcpy(fields[used].value, equals + 1, value_length + 1);
        used++;
    }
    *out_count = used;
    return ST_OK;
}
