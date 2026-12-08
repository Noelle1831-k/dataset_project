#include "common.h"

bool lex_has(const Params *params, const char *key) {
    size_t i;
    for (i = 0; i < params->count; i++) {
        if (strcmp(params->keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const Params *params, const char *key) {
    size_t i;
    for (i = 0; i < params->count; i++) {
        if (strcmp(params->keys[i], key) == 0) {
            return params->vals[i];
        }
    }
    return NULL;
}

StatusCode lex_require(const Params *params, const char *const *required, size_t nrequired,
                       const char *const *optional, size_t noptional) {
    size_t i;
    size_t j;
    for (i = 0; i < params->count; i++) {
        bool allowed = false;
        for (j = 0; j < nrequired; j++) {
            if (strcmp(params->keys[i], required[j]) == 0) {
                allowed = true;
            }
        }
        for (j = 0; j < noptional; j++) {
            if (strcmp(params->keys[i], optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
    }
    for (i = 0; i < nrequired; i++) {
        if (!lex_has(params, required[i])) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t *out) {
    const char *p;
    char *end = NULL;
    long long value;
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    p = text;
    if (*p == '-') {
        p++;
    }
    if (*p == '\0') {
        return ST_BAD_ARG;
    }
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return ST_BAD_ARG;
        }
        p++;
    }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno != 0 || end == NULL || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (value < -FMT_CELL_LIMIT || value > FMT_CELL_LIMIT) {
        return ST_BAD_ARG;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_ints(const char *text, size_t width, int64_t *out) {
    const char *p;
    size_t i;
    if (text == NULL || width == 0 || width > FMT_MAX_COLS) {
        return ST_BAD_ARG;
    }
    p = text;
    for (i = 0; i < width; i++) {
        const char *start = p;
        char token[16];
        size_t length;
        StatusCode status;
        if (*p == '-') {
            p++;
        }
        if (!isdigit((unsigned char)*p)) {
            return ST_BAD_ARG;
        }
        while (isdigit((unsigned char)*p)) {
            p++;
        }
        length = (size_t)(p - start);
        if (length == 0 || length >= sizeof(token)) {
            return ST_BAD_ARG;
        }
        memcpy(token, start, length);
        token[length] = '\0';
        status = lex_int(token, &out[i]);
        if (status != ST_OK) {
            return status;
        }
        if (i + 1 < width) {
            if (*p != ',') {
                return ST_BAD_ARG;
            }
            p++;
        } else if (*p != '\0') {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_csv(const char *text, size_t limit, TokenList *out) {
    const char *p;
    out->count = 0;
    if (text == NULL || *text == '\0' || limit > FMT_MAX_COLS) {
        return ST_BAD_ARG;
    }
    p = text;
    while (true) {
        const char *comma = strchr(p, ',');
        size_t length = comma == NULL ? strlen(p) : (size_t)(comma - p);
        if (length == 0 || length > FMT_MAX_COL_NAME || out->count >= limit) {
            return ST_BAD_ARG;
        }
        memcpy(out->items[out->count], p, length);
        out->items[out->count][length] = '\0';
        out->count++;
        if (comma == NULL) {
            break;
        }
        p = comma + 1;
    }
    return out->count == 0 ? ST_BAD_ARG : ST_OK;
}

StatusCode lex_tokenize(const char *line, ParsedLine *out) {
    char work[2048];
    char *token;
    size_t length = strlen(line);
    memset(out, 0, sizeof(*out));
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    token = strtok(work, " \t\r\n\v\f");
    if (token == NULL || strlen(token) >= FMT_CMD_SIZE) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; token[i] != '\0'; i++) {
        if (!isalpha((unsigned char)token[i])) {
            return ST_SYNTAX;
        }
    }
    for (size_t i = 0; token[i] != '\0'; i++) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[strlen(token)] = '\0';
    token = strtok(NULL, " \t\r\n\v\f");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        char *second;
        size_t keylen;
        size_t vallen;
        if (equals == NULL || equals == token) {
            return ST_SYNTAX;
        }
        second = strchr(equals + 1, '=');
        if (second != NULL || *(equals + 1) == '\0') {
            return ST_SYNTAX;
        }
        if (out->params.count >= FMT_MAX_PARAMS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        keylen = strlen(token);
        vallen = strlen(equals + 1);
        if (keylen >= FMT_KEY_SIZE || vallen >= FMT_VAL_SIZE || lex_has(&out->params, token)) {
            return ST_SYNTAX;
        }
        memcpy(out->params.keys[out->params.count], token, keylen + 1);
        memcpy(out->params.vals[out->params.count], equals + 1, vallen + 1);
        out->params.count++;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return ST_OK;
}
