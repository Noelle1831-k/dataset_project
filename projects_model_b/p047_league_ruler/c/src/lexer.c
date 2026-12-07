#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BOUNDS: return "BOUNDS";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_POLICY: return "POLICY";
    case ST_ROLLBACK: return "ROLLBACK";
    }
    return "SYNTAX";
}

bool lex_has(const Params *params, const char *key) {
    int index = 0;
    for (index = 0; index < params->argc; ++index) {
        if (strcmp(params->args[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

static const char *lex_get(const Params *params, const char *key) {
    int index = 0;
    for (index = 0; index < params->argc; ++index) {
        if (strcmp(params->args[index].key, key) == 0) {
            return params->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse(const char *line, Params *params) {
    char token[VALUE_LEN];
    size_t length;
    const char *cursor = line;
    memset(params, 0, sizeof(*params));
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) {
                return ST_SYNTAX;
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (params->command[0] == '\0') {
            size_t index = 0;
            if (length == 0 || length >= KEY_LEN) {
                return ST_SYNTAX;
            }
            for (index = 0; index < length; ++index) {
                if (!isupper((unsigned char)token[index])) {
                    return ST_SYNTAX;
                }
            }
            strcpy(params->command, token);
            continue;
        }
        if (params->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        {
            char *equals = strchr(token, '=');
            char *last = strrchr(token, '=');
            size_t index = 0;
            Pair *pair = &params->args[params->argc];
            if (equals == NULL || equals == token || equals != last ||
                equals[1] == '\0') {
                return ST_SYNTAX;
            }
            if ((size_t)(equals - token) >= KEY_LEN ||
                strlen(equals + 1) >= VALUE_LEN) {
                return ST_SYNTAX;
            }
            for (index = 0; index < (size_t)(equals - token); ++index) {
                char character = token[index];
                if (character != '_' && !islower((unsigned char)character)) {
                    return ST_SYNTAX;
                }
            }
            memcpy(pair->key, token, (size_t)(equals - token));
            pair->key[equals - token] = '\0';
            strcpy(pair->value, equals + 1);
            if (lex_has(params, pair->key)) {
                return ST_SYNTAX;
            }
            params->argc++;
        }
    }
    if (params->command[0] == '\0') {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_ensure_keys(const Params *params, const char *const *required,
                           int required_count, const char *const *optional,
                           int optional_count) {
    int index = 0;
    int extra = 0;
    for (index = 0; index < required_count; ++index) {
        if (!lex_has(params, required[index])) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < params->argc; ++index) {
        int allowed = 0;
        int scan = 0;
        for (scan = 0; scan < required_count; ++scan) {
            if (strcmp(params->args[index].key, required[scan]) == 0) {
                allowed = 1;
            }
        }
        for (scan = 0; scan < optional_count; ++scan) {
            if (strcmp(params->args[index].key, optional[scan]) == 0) {
                allowed = 1;
            }
        }
        if (!allowed) {
            extra = 1;
        }
    }
    return extra ? ST_SYNTAX : ST_OK;
}

StatusCode lex_int(const Params *params, const char *key, int64_t low,
                   int64_t high, int64_t *value) {
    const char *raw = lex_get(params, key);
    size_t start = 0;
    size_t length = 0;
    size_t index = 0;
    int64_t number = 0;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    if (raw[0] == '-') {
        start = 1;
    }
    length = strlen(raw);
    if (start >= length) {
        return ST_BAD_ARG;
    }
    if (length - start > 12) {
        return ST_BOUNDS;
    }
    for (index = start; index < length; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return ST_BAD_ARG;
        }
        number = number * 10 + (raw[index] - '0');
    }
    if (raw[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return ST_BOUNDS;
    }
    *value = number;
    return ST_OK;
}

StatusCode lex_ident(const Params *params, const char *key, size_t max_len,
                     char *out) {
    const char *raw = lex_get(params, key);
    size_t length = 0;
    size_t index = 0;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(raw);
    if (length == 0) {
        return ST_BAD_ARG;
    }
    if (length > max_len) {
        return ST_BOUNDS;
    }
    for (index = 0; index < length; ++index) {
        char character = raw[index];
        if (!isalnum((unsigned char)character) && character != '_' &&
            character != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length);
    out[length] = '\0';
    return ST_OK;
}
