#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_ARGS: return "ARGS";
        case ST_VALUE: return "VALUE";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOUSER: return "NOUSER";
        case ST_EMPTY: return "EMPTY";
        case ST_LIMIT: return "LIMIT";
        case ST_HISTORY: return "HISTORY";
        case ST_CMD: return "CMD";
        case ST_OK: break;
    }
    return "OK";
}

int lex_tokenize(char *line, char **tokens, int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < capacity) {
        tokens[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

char *args_get(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) return args->values[i];
    }
    return NULL;
}

static int is_allowed(const char *key, const char *const *required, int nrequired,
                      const char *const *optional, int noptional) {
    int i;
    for (i = 0; i < nrequired; ++i) {
        if (strcmp(key, required[i]) == 0) return 1;
    }
    for (i = 0; i < noptional; ++i) {
        if (strcmp(key, optional[i]) == 0) return 1;
    }
    return 0;
}

int lex_parse_pairs(char **tokens, int ntokens, const char *const *required,
                    int nrequired, const char *const *optional, int noptional,
                    Args *args, StatusCode *status) {
    int i;
    int j;
    args->count = 0;
    for (i = 0; i < ntokens; ++i) {
        char *split = strchr(tokens[i], '=');
        char *key;
        char *value;
        if (split == NULL || args->count >= MAX_ARGS) {
            *status = ST_ARGS;
            return 0;
        }
        *split = '\0';
        key = tokens[i];
        value = split + 1;
        if (*key == '\0' || *value == '\0' ||
            !is_allowed(key, required, nrequired, optional, noptional)) {
            *status = ST_ARGS;
            return 0;
        }
        for (j = 0; j < args->count; ++j) {
            if (strcmp(args->keys[j], key) == 0) {
                *status = ST_ARGS;
                return 0;
            }
        }
        args->keys[args->count] = key;
        args->values[args->count] = value;
        args->count += 1;
    }
    for (i = 0; i < nrequired; ++i) {
        if (args_get(args, required[i]) == NULL) {
            *status = ST_ARGS;
            return 0;
        }
    }
    *status = ST_OK;
    return 1;
}

int lex_int(const char *raw, i64 *value, StatusCode *status) {
    size_t i = raw[0] == '-' ? 1u : 0u;
    char *end = NULL;
    long long parsed;
    if (raw[0] == '\0' || (raw[0] == '-' && raw[1] == '\0')) {
        *status = ST_VALUE;
        return 0;
    }
    for (; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) {
            *status = ST_VALUE;
            return 0;
        }
    }
    errno = 0;
    parsed = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        *status = ST_VALUE;
        return 0;
    }
    *value = (i64)parsed;
    *status = ST_OK;
    return 1;
}

int lex_id(const char *raw) {
    size_t i;
    size_t len = strlen(raw);
    if (len == 0 || len > 24) return 0;
    for (i = 0; i < len; ++i) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_' && raw[i] != '-') return 0;
    }
    return 1;
}

int lex_name(const char *raw) {
    size_t i;
    size_t len = strlen(raw);
    if (len == 0 || len > 32) return 0;
    for (i = 0; i < len; ++i) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_' && raw[i] != '-') return 0;
    }
    return 1;
}
