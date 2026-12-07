#include "common.h"

const char *st_code_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP: return "DUP";
        case ST_RANGE: return "RANGE";
        case ST_REVISION: return "REVISION";
        case ST_FULL: return "FULL";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_COMMAND: return "COMMAND";
        default: return "INTERNAL";
    }
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    size_t i = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[i] == '\0') return ST_BAD_ARG;
    for (; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) return ST_BAD_ARG;
    }
    int64_t value = strtoll(text, NULL, 10);
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

bool lex_id(const char *value) {
    size_t length = value == NULL ? 0 : strlen(value);
    if (length < 1 || length > 16) return false;
    for (size_t i = 0; i < length; i++) {
        char ch = value[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_rule(const char *value) {
    size_t length = value == NULL ? 0 : strlen(value);
    if (length < 2 || length > 16) return false;
    for (size_t i = 0; i < length; i++) {
        char ch = value[i];
        if (!isupper((unsigned char)ch) && !isdigit((unsigned char)ch) && ch != '_') return false;
    }
    return true;
}

StatusCode lex_parse(const char *line, Args *args) {
    char work[512];
    memset(args, 0, sizeof(*args));
    strncpy(work, line, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return ST_OK;
    if (strlen(token) >= sizeof(args->command)) return ST_SYNTAX;
    for (size_t i = 0; token[i] != '\0'; i++) {
        if (!isalpha((unsigned char)token[i])) return ST_SYNTAX;
        args->command[i] = (char)toupper((unsigned char)token[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token) return ST_SYNTAX;
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        for (size_t i = 0; key[i] != '\0'; i++) key[i] = (char)tolower((unsigned char)key[i]);
        if (key[0] == '\0' || strlen(key) >= sizeof(args->keys[0]) || strlen(value) >= sizeof(args->vals[0]) || args->count >= MAX_ARGS) return ST_BAD_ARG;
        for (int i = 0; i < args->count; i++) if (strcmp(args->keys[i], key) == 0) return ST_SYNTAX;
        strcpy(args->keys[args->count], key);
        strcpy(args->vals[args->count], value);
        args->count++;
    }
    return ST_OK;
}

bool lex_has(const Args *args, const char *key) {
    for (int i = 0; i < args->count; i++) if (strcmp(args->keys[i], key) == 0) return true;
    return false;
}

const char *lex_get(const Args *args, const char *key) {
    for (int i = 0; i < args->count; i++) if (strcmp(args->keys[i], key) == 0) return args->vals[i];
    return NULL;
}

StatusCode lex_only(const Args *args, const char *const allowed[]) {
    for (int i = 0; i < args->count; i++) {
        bool known = false;
        for (int j = 0; allowed[j] != NULL; j++) if (strcmp(args->keys[i], allowed[j]) == 0) known = true;
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}
