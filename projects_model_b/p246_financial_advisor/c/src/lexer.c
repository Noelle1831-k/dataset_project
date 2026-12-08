#include "common.h"

StatusCode lex_split(char *line, char tokens[][TOKEN_LEN], int max_tokens, int *ntokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        size_t length = strlen(token);
        if (count >= max_tokens || length >= TOKEN_LEN) {
            return ST_SYNTAX;
        }
        strcpy(tokens[count], token);
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    *ntokens = count;
    return count == 0 ? ST_SYNTAX : ST_OK;
}

StatusCode lex_command(char tokens[][TOKEN_LEN], int ntokens, char *command, size_t size) {
    if (ntokens <= 0) {
        return ST_SYNTAX;
    }
    const char *raw = tokens[0];
    size_t length = strlen(raw);
    if (length == 0 || length >= size) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!isalpha((unsigned char)raw[i]) || !isupper((unsigned char)raw[i])) {
            return ST_SYNTAX;
        }
    }
    strcpy(command, raw);
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *value) {
    size_t length = strlen(raw);
    if (length == 0) {
        return ST_BAD_ARG;
    }
    if (length > 1 && raw[0] == '0') {
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    for (size_t i = 0; i < length; i += 1) {
        if (raw[i] < '0' || raw[i] > '9') {
            return ST_BAD_ARG;
        }
        int64_t digit = (int64_t)(raw[i] - '0');
        if (parsed > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + digit;
    }
    if (parsed < low || parsed > high) {
        return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_fields(char tokens[][TOKEN_LEN], int ntokens, const char *const *allowed,
                      int nallowed, FieldMap *fields) {
    fields->count = 0;
    for (int i = 0; i < ntokens; i += 1) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - tokens[i]);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= sizeof(fields->items[0].key) ||
            value_length == 0 || value_length >= sizeof(fields->items[0].value)) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = tokens[i];
        char *value = equals + 1;
        int permit = 0;
        for (int j = 0; j < nallowed; j += 1) {
            if (strcmp(key, allowed[j]) == 0) {
                permit = 1;
                break;
            }
        }
        if (!permit) {
            return ST_SYNTAX;
        }
        for (int j = 0; j < fields->count; j += 1) {
            if (strcmp(fields->items[j].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        strncpy(fields->items[fields->count].key, key, key_length);
        fields->items[fields->count].key[key_length] = '\0';
        strcpy(fields->items[fields->count].value, value);
        fields->count += 1;
        if (fields->count > MAX_FIELDS) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

const char *lex_get(const FieldMap *fields, const char *key) {
    for (int i = 0; i < fields->count; i += 1) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return fields->items[i].value;
        }
    }
    return NULL;
}

int lex_has(const FieldMap *fields, const char *key) {
    return lex_get(fields, key) != NULL;
}

StatusCode lex_require(const FieldMap *fields, const char *const *required, int nrequired) {
    for (int i = 0; i < nrequired; i += 1) {
        if (!lex_has(fields, required[i])) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_ident(const char *raw, size_t max_len, int allow_dash) {
    size_t length = strlen(raw);
    if (length == 0 || length > max_len) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = raw[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                 (ch >= '0' && ch <= '9') || ch == '_';
        if (allow_dash && ch == '-') {
            ok = 1;
        }
        if (!ok) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
