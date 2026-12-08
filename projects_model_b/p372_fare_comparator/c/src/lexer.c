#include "common.h"

int lex_valid_id(const char *value, size_t limit) {
    size_t len;
    size_t i;
    if (value == NULL) {
        return 0;
    }
    len = strlen(value);
    if (len == 0 || len > limit) {
        return 0;
    }
    for (i = 0; i < len; ++i) {
        char ch = value[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

static int lex_token(const char **cursor, char *out, size_t cap) {
    const char *pos = *cursor;
    size_t used = 0;
    while (*pos != '\0' && isspace((unsigned char)*pos)) {
        ++pos;
    }
    if (*pos == '\0') {
        *cursor = pos;
        return 0;
    }
    while (*pos != '\0' && !isspace((unsigned char)*pos)) {
        if (used + 1 >= cap) {
            return -1;
        }
        out[used++] = *pos++;
    }
    out[used] = '\0';
    *cursor = pos;
    return 1;
}

StatusCode lex_parse(const char *line, char *command, Args *args) {
    const char *cursor = line;
    char token[ARG_VALUE];
    int state;
    int i;
    args->count = 0;
    state = lex_token(&cursor, command, ARG_KEY);
    if (state < 0) {
        return ST_BAD_SYNTAX;
    }
    if (state == 0) {
        command[0] = '\0';
        return ST_OK;
    }
    for (i = 0; command[i] != '\0'; ++i) {
        char ch = command[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            return ST_BAD_SYNTAX;
        }
        command[i] = (char)toupper((unsigned char)ch);
    }
    while ((state = lex_token(&cursor, token, sizeof token)) > 0) {
        char *eq = strchr(token, '=');
        size_t key_len;
        if (eq == NULL || eq == token || eq[1] == '\0') {
            return ST_BAD_SYNTAX;
        }
        if (args->count >= MAX_ARGS) {
            return ST_BAD_SYNTAX;
        }
        key_len = (size_t)(eq - token);
        if (key_len >= ARG_KEY) {
            return ST_BAD_SYNTAX;
        }
        memcpy(args->items[args->count].key, token, key_len);
        args->items[args->count].key[key_len] = '\0';
        if (strlen(eq + 1) >= ARG_VALUE) {
            return ST_BAD_SYNTAX;
        }
        strcpy(args->items[args->count].value, eq + 1);
        for (i = 0; i < args->count; ++i) {
            if (strcmp(args->items[i].key, args->items[args->count].key) == 0) {
                return ST_BAD_SYNTAX;
            }
        }
        args->count += 1;
    }
    return state < 0 ? ST_BAD_SYNTAX : ST_OK;
}

static const char *lex_arg(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const Args *args, const char *const *keys, int count) {
    int i;
    if (args->count != count) {
        return ST_BAD_SYNTAX;
    }
    for (i = 0; i < count; ++i) {
        if (lex_arg(args, keys[i]) == NULL) {
            return ST_BAD_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const Args *args, const char *key, int64_t low, int64_t high,
                   int64_t *out) {
    const char *raw = lex_arg(args, key);
    size_t start;
    size_t i;
    int64_t value = 0;
    int negative;
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    negative = raw[0] == '-';
    start = negative ? 1u : 0u;
    if (raw[start] == '\0') {
        return ST_BAD_ARG;
    }
    for (i = start; raw[i] != '\0'; ++i) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        if (value > (INT64_MAX - 9) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_text(const Args *args, const char *key, size_t limit,
                    char *out, size_t cap) {
    const char *raw = lex_arg(args, key);
    if (raw == NULL || !lex_valid_id(raw, limit) || strlen(raw) >= cap) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}
