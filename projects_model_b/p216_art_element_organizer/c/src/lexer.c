#include "common.h"

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0' && count < max_tokens) {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index++;
        }
        if (line[index] == '\0') break;
        size_t length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length + 1 < TOKEN_LEN) {
                tokens[count][length] = line[index];
                length++;
            }
            index++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int lex_valid_id(const char *text) {
    const size_t length = strlen(text);
    if (length < 1 || length > 12) return 0;
    for (size_t index = 0; index < length; index++) {
        const char character = text[index];
        if (!isalnum((unsigned char)character) && character != '-'
            && character != '_') {
            return 0;
        }
    }
    return 1;
}

int lex_valid_text(const char *text, size_t limit) {
    const size_t length = strlen(text);
    if (length < 1 || length > limit) return 0;
    for (size_t index = 0; index < length; index++) {
        const unsigned char code = (unsigned char)text[index];
        if (code < 32 || code > 126 || text[index] == '=') return 0;
    }
    return 1;
}

int lex_field_has(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) return 1;
    }
    return 0;
}

int lex_field_get(const Fields *fields, const char *key, const char **value) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            *value = fields->items[index].value;
            return 1;
        }
    }
    return 0;
}

StatusCode lex_parse_fields(char tokens[][TOKEN_LEN], int ntok, int start,
                            const char *const *allowed, int nallowed,
                            Fields *fields, const char **error) {
    fields->count = 0;
    for (int index = start; index < ntok; index++) {
        const char *token = tokens[index];
        const char *separator = strchr(token, '=');
        if (separator == NULL || strchr(separator + 1, '=') != NULL) {
            *error = "ERR SYNTAX";
            return ST_BAD_ARG;
        }
        if (separator == token || separator[1] == '\0') {
            *error = "ERR ARG";
            return ST_BAD_ARG;
        }
        if (fields->count >= FIELD_MAX) {
            *error = "ERR ARG";
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(separator - token);
        size_t value_length = strlen(separator + 1);
        if (key_length >= sizeof(fields->items[0].key)
            || value_length >= sizeof(fields->items[0].value)) {
            *error = "ERR ARG";
            return ST_BAD_ARG;
        }
        for (int prior = 0; prior < fields->count; prior++) {
            if (strlen(fields->items[prior].key) == key_length
                && strncmp(fields->items[prior].key, token, key_length) == 0) {
                *error = "ERR ARG";
                return ST_BAD_ARG;
            }
        }
        memcpy(fields->items[fields->count].key, token, key_length);
        fields->items[fields->count].key[key_length] = '\0';
        memcpy(fields->items[fields->count].value, separator + 1, value_length);
        fields->items[fields->count].value[value_length] = '\0';
        bool permitted = nallowed == 0;
        for (int slot = 0; slot < nallowed; slot++) {
            if (strcmp(fields->items[fields->count].key, allowed[slot]) == 0) {
                permitted = true;
                break;
            }
        }
        if (!permitted) {
            *error = "ERR ARG";
            return ST_BAD_ARG;
        }
        fields->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value, const char **error) {
    if (text == NULL || text[0] == '\0') {
        *error = "ERR TYPE";
        return ST_BAD_ARG;
    }
    size_t index = 0;
    int sign = 1;
    if (text[index] == '+' || text[index] == '-') {
        if (text[index] == '-') sign = -1;
        index++;
    }
    if (text[index] == '\0') {
        *error = "ERR TYPE";
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            *error = "ERR TYPE";
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + (text[index] - '0');
        if (parsed > 4000000000LL) {
            *error = "ERR RANGE";
            return ST_BAD_ARG;
        }
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        *error = "ERR RANGE";
        return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}
