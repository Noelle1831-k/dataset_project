#include "common.h"

const char *lex_error(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "ERR ARG";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    case ST_EMPTY: return "ERR EMPTY";
    case ST_SYNTAX: return "ERR SYNTAX";
    case ST_TYPE: return "ERR TYPE";
    case ST_BOUNDS: return "ERR BOUNDS";
    case ST_DUPLICATE: return "ERR DUPLICATE";
    case ST_CAPACITY: return "ERR CAPACITY";
    case ST_ROLLBACK: return "ERR ROLLBACK";
    case ST_UNKNOWN: return "ERR UNKNOWN";
    case ST_OK: return "";
    }
    return "ERR UNKNOWN";
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out) {
    char work[4096];
    size_t length = strlen(raw);
    char *token;
    out->command[0] = '\0';
    out->nparams = 0;
    if (length >= sizeof(work)) {
        length = sizeof(work) - 1;
    }
    memcpy(work, raw, length);
    work[length] = '\0';
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strchr(token, '=') != NULL || strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    memcpy(out->command, token, strlen(token) + 1);
    for (size_t i = 0; out->command[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)out->command[i]);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || strchr(equal + 1, '=') != NULL ||
            equal[1] == '\0' || out->nparams >= MAX_PARAMS) {
            return ST_SYNTAX;
        }
        if ((size_t)(equal - token) >= sizeof(out->params[0].key) ||
            strlen(equal + 1) >= sizeof(out->params[0].value)) {
            return ST_SYNTAX;
        }
        Param *param = &out->params[out->nparams];
        memcpy(param->key, token, (size_t)(equal - token));
        param->key[equal - token] = '\0';
        memcpy(param->value, equal + 1, strlen(equal + 1) + 1);
        for (size_t i = 0; param->key[i] != '\0'; ++i) {
            param->key[i] = (char)tolower((unsigned char)param->key[i]);
            if (!isalnum((unsigned char)param->key[i]) && param->key[i] != '_') {
                return ST_SYNTAX;
            }
        }
        for (int i = 0; i < out->nparams; ++i) {
            if (strcmp(out->params[i].key, param->key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->nparams += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

const char *lex_param(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->nparams; ++i) {
        if (strcmp(line->params[i].key, key) == 0) {
            return line->params[i].value;
        }
    }
    return NULL;
}

StatusCode lex_check_keys(const ParsedLine *line, const char *const *allowed, size_t nallowed) {
    for (int i = 0; i < line->nparams; ++i) {
        bool found = false;
        for (size_t j = 0; j < nallowed; ++j) {
            if (strcmp(line->params[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_i64(const char *raw, int64_t *out) {
    size_t index = 0;
    size_t digits = 0;
    bool negative = false;
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') {
        return ST_TYPE;
    }
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    for (size_t i = index; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) {
            return ST_TYPE;
        }
        digits += 1;
    }
    if (digits == 0 || digits > 19) {
        return ST_TYPE;
    }
    for (; raw[index] != '\0'; ++index) {
        int64_t digit = raw[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_TYPE;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_read_i64(const ParsedLine *line, const char *key, bool required,
                        int64_t fallback, int64_t minimum, int64_t maximum,
                        int64_t *out) {
    const char *raw = lex_param(line, key);
    int64_t value = 0;
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    if (lex_parse_i64(raw, &value) != ST_OK) {
        return ST_TYPE;
    }
    if (value < minimum || value > maximum) {
        return ST_BOUNDS;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_read_choice(const ParsedLine *line, const char *key,
                           const char *const *allowed, size_t nallowed,
                           const char *fallback, char *out, size_t out_size) {
    const char *raw = lex_param(line, key);
    if (raw == NULL) {
        if (strlen(fallback) >= out_size) {
            return ST_BAD_ARG;
        }
        memcpy(out, fallback, strlen(fallback) + 1);
        return ST_OK;
    }
    for (size_t i = 0; i < nallowed; ++i) {
        if (strcmp(raw, allowed[i]) == 0) {
            if (strlen(raw) >= out_size) {
                return ST_BAD_ARG;
            }
            memcpy(out, raw, strlen(raw) + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
