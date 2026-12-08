#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ERR ARG";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    case ST_DUPLICATE: return "ERR DUPLICATE";
    case ST_EMPTY: return "ERR EMPTY";
    case ST_RANGE: return "ERR RANGE";
    case ST_SYNTAX: return "ERR SYNTAX";
    default: return "ERR SYNTAX";
    }
}

StatusCode lex_parse_uint(const char *raw, int64_t lo, int64_t hi, int64_t *out) {
    size_t i;
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') return ST_BAD_ARG;
    for (i = 0; raw[i] != '\0'; ++i) {
        if (raw[i] < '0' || raw[i] > '9') return ST_BAD_ARG;
        value = value * 10 + (raw[i] - '0');
    }
    if (value < lo || value > hi) return ST_RANGE;
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_line(char *line, Parsed *out) {
    char copy[512];
    char *token;
    char *at;
    size_t i;
    int n = 0;
    static const char *commands[] = {"INDEX", "UPDATE", "REMOVE", "REPORT", "FILTER", "ROLLBACK", "EXIT", "QUIT"};
    memset(out, 0, sizeof(*out));
    if (strlen(line) >= sizeof(copy)) return ST_BAD_ARG;
    strcpy(copy, line);
    token = strtok(copy, " \t\r\n");
    if (token == NULL) return ST_EMPTY;
    for (i = 0; token[i] != '\0' && i < sizeof(out->command) - 1; ++i)
        out->command[i] = (char)toupper((unsigned char)token[i]);
    out->command[i] = '\0';
    for (i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i)
        if (strcmp(out->command, commands[i]) == 0) break;
    if (i == sizeof(commands) / sizeof(commands[0])) return ST_SYNTAX;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (n >= MAX_FIELDS) return ST_BAD_ARG;
        at = strchr(token, '=');
        if (at == NULL || at == token || at[1] == '\0') return ST_SYNTAX;
        if (at - token >= (long)sizeof(out->fields[n].key)) return ST_BAD_ARG;
        for (i = 0; token + i < at; ++i) {
            char ch = (char)tolower((unsigned char)token[i]);
            if (!(islower((unsigned char)ch) || ch == '_')) return ST_SYNTAX;
            out->fields[n].key[i] = ch;
        }
        out->fields[n].key[i] = '\0';
        if (strlen(at + 1) >= sizeof(out->fields[n].value)) return ST_BAD_ARG;
        for (i = 0; i < (size_t)n; ++i)
            if (strcmp(out->fields[n].key, out->fields[i].key) == 0) return ST_SYNTAX;
        strcpy(out->fields[n].value, at + 1);
        ++n;
    }
    out->nfields = n;
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    int i;
    for (i = 0; i < parsed->nfields; ++i)
        if (strcmp(parsed->fields[i].key, key) == 0) return parsed->fields[i].value;
    return NULL;
}

StatusCode lex_require_only(const Parsed *parsed, const char *const *allowed, int count) {
    int i, j;
    for (i = 0; i < parsed->nfields; ++i) {
        for (j = 0; j < count; ++j) if (strcmp(parsed->fields[i].key, allowed[j]) == 0) break;
        if (j == count) return ST_BAD_ARG;
    }
    return ST_OK;
}
