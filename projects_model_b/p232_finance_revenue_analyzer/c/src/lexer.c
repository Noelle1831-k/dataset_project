#include "common.h"

static bool valid_command(const char *text)
{
    size_t i;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    for (i = 0; text[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)text[i];
        if (!((ch >= 'A' && ch <= 'Z') || ch == '_')) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse(const char *line, Command *out)
{
    char work[MAX_LINE];
    char *token;
    size_t length;
    memset(out, 0, sizeof(*out));
    length = strlen(line);
    if (length == 0 || length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    token = strtok(work, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->name)) {
        return ST_SYNTAX;
    }
    strcpy(out->name, token);
    for (size_t i = 0; out->name[i] != '\0'; ++i) {
        out->name[i] = (char)toupper((unsigned char)out->name[i]);
    }
    if (!valid_command(out->name)) {
        return ST_SYNTAX;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (out->pair_count >= MAX_PAIRS || equals == NULL || equals == token ||
            equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(equals - token);
        size_t value_len = strlen(equals + 1);
        if (key_len >= sizeof(out->pairs[0].key) ||
            value_len >= sizeof(out->pairs[0].value)) {
            return ST_SYNTAX;
        }
        memcpy(out->pairs[out->pair_count].key, token, key_len);
        out->pairs[out->pair_count].key[key_len] = '\0';
        strcpy(out->pairs[out->pair_count].value, equals + 1);
        for (int i = 0; i < out->pair_count; ++i) {
            if (strcmp(out->pairs[i].key, out->pairs[out->pair_count].key) == 0) {
                return ST_SYNTAX;
            }
        }
        ++out->pair_count;
    }
    return ST_OK;
}

const char *lex_get(const Command *cmd, const char *key)
{
    for (int i = 0; i < cmd->pair_count; ++i) {
        if (strcmp(cmd->pairs[i].key, key) == 0) {
            return cmd->pairs[i].value;
        }
    }
    return NULL;
}

bool lex_has(const Command *cmd, const char *key)
{
    return lex_get(cmd, key) != NULL;
}

StatusCode lex_check(const Command *cmd, const char *const allowed[],
                     const char *const required[])
{
    for (int i = 0; i < cmd->pair_count; ++i) {
        bool found = false;
        for (int j = 0; allowed[j] != NULL; ++j) {
            if (strcmp(cmd->pairs[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    for (int i = 0; required[i] != NULL; ++i) {
        if (!lex_has(cmd, required[i])) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    size_t index = 0;
    bool negative = false;
    bool overflow = false;
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') {
        return ST_ARG;
    }
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_ARG;
    }
    for (; text[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)text[index];
        int digit;
        if (ch < '0' || ch > '9') {
            return ST_ARG;
        }
        digit = ch - '0';
        if (value > (INT64_MAX - digit) / 10) {
            overflow = true;
        } else {
            value = value * 10 + digit;
        }
    }
    if (overflow) {
        return ST_RANGE;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

const char *st_code(StatusCode status)
{
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_STATE: return "STATE";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}
