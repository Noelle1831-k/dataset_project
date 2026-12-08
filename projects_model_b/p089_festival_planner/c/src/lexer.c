#include "common.h"

const char *status_text(StatusCode code)
{
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_COMMAND: return "COMMAND";
        case ST_STATE: return "STATE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_ROLLBACK: return "ROLLBACK";
        case ST_LIMIT: return "LIMIT";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}

const char *lex_get(const ParsedLine *line, const char *key)
{
    int i;
    for (i = 0; i < line->argc; ++i) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse(const char *text, ParsedLine *out)
{
    char work[MAX_LINE];
    char *token;
    size_t len = strlen(text);
    if (len >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, text, len + 1U);
    out->argc = 0;
    out->command[0] = '\0';
    token = strtok(work, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    strcpy(out->command, token);
    for (len = 0; out->command[len] != '\0'; ++len) {
        unsigned char ch = (unsigned char) out->command[len];
        if (!isalpha(ch)) {
            return ST_COMMAND;
        }
        out->command[len] = (char) toupper(ch);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equal;
        char *second;
        size_t key_len;
        size_t value_len;
        if (out->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            return ST_SYNTAX;
        }
        second = strchr(equal + 1, '=');
        if (second != NULL) {
            return ST_SYNTAX;
        }
        key_len = (size_t) (equal - token);
        value_len = strlen(equal + 1);
        if (key_len == 0 || key_len >= sizeof(out->args[0].key)
            || value_len >= sizeof(out->args[0].value)) {
            return ST_SYNTAX;
        }
        if (token[0] < 'a' || token[0] > 'z') {
            return ST_SYNTAX;
        }
        for (size_t i = 1; i < key_len; ++i) {
            char ch = token[i];
            if (!islower((unsigned char) ch) && !isdigit((unsigned char) ch) && ch != '_') {
                return ST_SYNTAX;
            }
        }
        memcpy(out->args[out->argc].key, token, key_len);
        out->args[out->argc].key[key_len] = '\0';
        memcpy(out->args[out->argc].value, equal + 1, value_len + 1U);
        for (int i = 0; i < out->argc; ++i) {
            if (strcmp(out->args[i].key, out->args[out->argc].key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->argc += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_require(const ParsedLine *line, const char *keys[], int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        if (lex_get(line, keys[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_reject(const ParsedLine *line, const char *keys[], int count)
{
    int i;
    int j;
    for (i = 0; i < line->argc; ++i) {
        bool allowed = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(line->args[i].key, keys[j]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low,
                   int64_t high, int64_t *out)
{
    const char *raw = lex_get(line, key);
    size_t i = 0;
    bool negative = false;
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        i = 1;
    }
    if (raw[i] == '\0') {
        return ST_BAD_ARG;
    }
    for (; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char) raw[i])) {
            return ST_BAD_ARG;
        }
        if (value > 1000000000000000LL) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (raw[i] - '0');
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
