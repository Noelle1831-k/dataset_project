#include "common.h"

static int same(const char *a, const char *b) { return strcmp(a, b) == 0; }

StatusCode lex_tokenize(const char *line, Parsed *parsed) {
    char work[2048];
    memset(parsed, 0, sizeof(*parsed));
    snprintf(work, sizeof(work), "%s", line);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return ST_OK;
    snprintf(parsed->command, sizeof(parsed->command), "%s", token);
    if (same(parsed->command, "EXIT") || same(parsed->command, "QUIT") || same(parsed->command, "EOF")) {
        parsed->stop = 1;
        return strtok(NULL, " \t\r\n") == NULL ? ST_OK : ST_BAD_ARG;
    }
    if (!same(parsed->command, "CREATE") && !same(parsed->command, "NOTE") &&
        !same(parsed->command, "UPDATE") && !same(parsed->command, "REMOVE") &&
        !same(parsed->command, "ROLLBACK") && !same(parsed->command, "QUERY")) return ST_SYNTAX;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' || strchr(equals + 1, '=') ||
            parsed->argc >= MAX_ARGS || (size_t)(equals - token) >= ARG_KEY_SIZE ||
            strlen(equals + 1) >= ARG_VALUE_SIZE) return ST_SYNTAX;
        *equals = '\0';
        for (int i = 0; i < parsed->argc; ++i) if (same(parsed->args[i].key, token)) return ST_SYNTAX;
        snprintf(parsed->args[parsed->argc].key, ARG_KEY_SIZE, "%s", token);
        snprintf(parsed->args[parsed->argc].value, ARG_VALUE_SIZE, "%s", equals + 1);
        parsed->argc++;
    }
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; ++i) if (same(parsed->args[i].key, key)) return parsed->args[i].value;
    return NULL;
}

int lex_has(const Parsed *parsed, const char *key) { return lex_get(parsed, key) != NULL; }

StatusCode lex_allow(const Parsed *parsed, const char *const *keys, int count) {
    for (int i = 0; i < parsed->argc; ++i) {
        int known = 0;
        for (int j = 0; j < count; ++j) known |= same(parsed->args[i].key, keys[j]);
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_require(const Parsed *parsed, const char *key, const char **value) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) return ST_BAD_ARG;
    *value = raw;
    return ST_OK;
}

StatusCode lex_int(const Parsed *parsed, const char *key, const int64_t *fallback,
                   int64_t low, int64_t high, int64_t *value) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) {
        if (fallback == NULL) return ST_BAD_ARG;
        *value = *fallback;
        return ST_OK;
    }
    int64_t number = 0;
    for (const char *p = raw; *p; ++p) {
        if (!isdigit((unsigned char)*p)) return ST_BAD_ARG;
        int digit = *p - '0';
        if (number > (INT64_MAX - digit) / 10) return ST_RANGE;
        number = number * 10 + digit;
    }
    if (number < low || number > high) return ST_RANGE;
    *value = number;
    return ST_OK;
}

StatusCode lex_enum(const Parsed *parsed, const char *key, const char *const *allowed,
                    int count, const char *fallback, const char **value) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) raw = fallback;
    if (raw == NULL) return ST_BAD_ARG;
    for (int i = 0; i < count; ++i) if (same(raw, allowed[i])) { *value = allowed[i]; return ST_OK; }
    return ST_BAD_ARG;
}

StatusCode lex_token(const Parsed *parsed, const char *key, const char *fallback, const char **value) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) raw = fallback;
    if (raw == NULL || !dom_is_word(raw, 24)) return ST_BAD_ARG;
    *value = raw;
    return ST_OK;
}

const char *lex_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_RANGE: return "RANGE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        default: return "INTERNAL";
    }
}
