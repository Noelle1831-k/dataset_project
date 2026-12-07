#include "common.h"

const Pair *lex_get(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; ++i) {
        if (strcmp(args->pairs[i].key, key) == 0) return &args->pairs[i];
    }
    return NULL;
}

StatusCode lex_parse(const char *line, char command[16], Args *args) {
    const char *p = line;
    char token[MAX_TOKEN];
    int command_len = 0;
    args->count = 0;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (!isalpha((unsigned char)*p) || command_len >= 15) return ST_SYNTAX;
        command[command_len++] = (char)toupper((unsigned char)*p);
        ++p;
    }
    command[command_len] = '\0';
    if (command_len == 0) return ST_SYNTAX;
    while (*p != '\0') {
        int len = 0;
        const char *equal;
        while (*p != '\0' && isspace((unsigned char)*p)) ++p;
        if (*p == '\0') break;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len >= MAX_TOKEN - 1) return ST_SYNTAX;
            token[len++] = *p++;
        }
        token[len] = '\0';
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') return ST_SYNTAX;
        if (strchr(equal + 1, '=') != NULL) return ST_SYNTAX;
        if (strlen(token) > 0 && equal - token >= 24) return ST_SYNTAX;
        if (args->count >= MAX_ARGS) return ST_SYNTAX;
        memcpy(args->pairs[args->count].key, token, (size_t)(equal - token));
        args->pairs[args->count].key[equal - token] = '\0';
        if (lex_get(args, args->pairs[args->count].key) != NULL) return ST_SYNTAX;
        snprintf(args->pairs[args->count].value, MAX_TOKEN, "%s", equal + 1);
        ++args->count;
    }
    return ST_OK;
}

bool lex_unknown(const Args *args, const char *const *allowed, int count) {
    int i, j;
    for (i = 0; i < args->count; ++i) {
        bool found = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(args->pairs[i].key, allowed[j]) == 0) { found = true; break; }
        }
        if (!found) return true;
    }
    return false;
}

StatusCode lex_int(const Args *args, const char *key, int64_t lo, int64_t hi,
                   bool required, int64_t fallback, int64_t *out) {
    const Pair *pair = lex_get(args, key);
    const char *raw;
    size_t i, start = 0;
    if (pair == NULL) {
        if (required) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    raw = pair->value;
    if (strlen(raw) > 12) return ST_RANGE;
    if (raw[0] == '-') { start = 1; if (raw[1] == '\0') return ST_TYPE; }
    for (i = start; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) return ST_TYPE;
    }
    *out = strtoll(raw, NULL, 10);
    if (*out < lo || *out > hi) return ST_RANGE;
    return ST_OK;
}

StatusCode lex_text(const Args *args, const char *key, size_t limit,
                    bool required, const char *fallback, char *out) {
    const Pair *pair = lex_get(args, key);
    size_t i;
    if (pair == NULL) {
        if (required) return ST_BAD_ARG;
        snprintf(out, limit + 1, "%s", fallback);
        return ST_OK;
    }
    if (strlen(pair->value) > limit) return ST_RANGE;
    for (i = 0; pair->value[i] != '\0'; ++i) {
        char ch = pair->value[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return ST_SYNTAX;
    }
    snprintf(out, limit + 1, "%s", pair->value);
    return ST_OK;
}

const char *lex_code(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_RANGE: return "RANGE";
        case ST_TYPE: return "TYPE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_CMD: return "CMD";
        case ST_STATE: return "STATE";
        default: return "STATE";
    }
}
