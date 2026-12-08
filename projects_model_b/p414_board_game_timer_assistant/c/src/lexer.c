#include "common.h"

#include <stdarg.h>

void err_set(CliError *err, StatusCode code, const char *fmt, ...)
{
    va_list args;
    err->code = code;
    va_start(args, fmt);
    vsnprintf(err->detail, sizeof(err->detail), fmt, args);
    va_end(args);
}

const char *st_name(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_DUP:
        return "DUP";
    case ST_STATE:
        return "STATE";
    case ST_RANGE:
        return "RANGE";
    }
    return "ARG";
}

char *lex_trim(char *raw)
{
    size_t len = strlen(raw);
    char *start = raw;
    while (len > 0 && isspace((unsigned char)raw[len - 1]) != 0) {
        raw[len - 1] = '\0';
        len -= 1;
    }
    while (*start != '\0' && isspace((unsigned char)*start) != 0) {
        start += 1;
    }
    return start;
}

const char *lex_get(const ParsedLine *line, const char *key)
{
    int index;
    for (index = 0; index < line->npairs; index += 1) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

static char *next_token(char **cursor)
{
    char *pos = *cursor;
    char *begin;
    size_t span;
    pos += strspn(pos, " \t\r\n\f\v");
    if (*pos == '\0') {
        *cursor = pos;
        return NULL;
    }
    begin = pos;
    span = strcspn(pos, " \t\r\n\f\v");
    pos += span;
    if (*pos != '\0') {
        *pos = '\0';
        pos += 1;
    }
    *cursor = pos;
    return begin;
}

static void lower_copy(char *dest, size_t cap, const char *src)
{
    size_t index;
    for (index = 0; index + 1 < cap && src[index] != '\0'; index += 1) {
        dest[index] = (char)tolower((unsigned char)src[index]);
    }
    dest[index] = '\0';
}

StatusCode lex_parse(char *line, ParsedLine *out, CliError *err)
{
    char *cursor = line;
    char *token = next_token(&cursor);
    memset(out, 0, sizeof(*out));
    if (token == NULL) {
        err_set(err, ST_SYNTAX, "cmd=");
        return ST_SYNTAX;
    }
    if (strlen(token) >= sizeof(out->cmd)) {
        err_set(err, ST_SYNTAX, "cmd=%s", token);
        return ST_SYNTAX;
    }
    for (size_t i = 0; token[i] != '\0'; i += 1) {
        out->cmd[i] = (char)toupper((unsigned char)token[i]);
    }
    out->cmd[strlen(token)] = '\0';
    while ((token = next_token(&cursor)) != NULL) {
        char *eq = strchr(token, '=');
        char *second;
        if (eq == NULL || (second = strchr(eq + 1, '=')) != NULL) {
            err_set(err, ST_SYNTAX, "pair=%s", token);
            return ST_SYNTAX;
        }
        *eq = '\0';
        if (token[0] == '\0' || eq[1] == '\0') {
            err_set(err, ST_SYNTAX, "key=%s", token);
            return ST_SYNTAX;
        }
        if (strlen(token) >= sizeof(out->pairs[0].key) ||
            strlen(eq + 1) >= sizeof(out->pairs[0].value) ||
            out->npairs >= MAX_PAIRS) {
            err_set(err, ST_SYNTAX, "pair=%s", token);
            return ST_SYNTAX;
        }
        lower_copy(out->pairs[out->npairs].key,
                   sizeof(out->pairs[out->npairs].key), token);
        for (int slot = 0; slot < out->npairs; slot += 1) {
            if (strcmp(out->pairs[slot].key,
                       out->pairs[out->npairs].key) == 0) {
                err_set(err, ST_SYNTAX, "key=%s",
                        out->pairs[out->npairs].key);
                return ST_SYNTAX;
            }
        }
        strcpy(out->pairs[out->npairs].value, eq + 1);
        out->npairs += 1;
    }
    return ST_OK;
}

StatusCode lex_check(const ParsedLine *line, const char *const *allowed,
                     int nallowed, const char *const *required,
                     int nrequired, CliError *err)
{
    int index;
    for (index = 0; index < line->npairs; index += 1) {
        int found = 0;
        for (int slot = 0; slot < nallowed; slot += 1) {
            if (strcmp(line->pairs[index].key, allowed[slot]) == 0) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            err_set(err, ST_SYNTAX, "key=%s", line->pairs[index].key);
            return ST_SYNTAX;
        }
    }
    for (index = 0; index < nrequired; index += 1) {
        if (lex_get(line, required[index]) == NULL) {
            err_set(err, ST_BAD_ARG, "missing=%s", required[index]);
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low,
                   int64_t high, int64_t *out, CliError *err)
{
    const char *text = lex_get(line, key);
    int64_t value = 0;
    if (text == NULL) {
        err_set(err, ST_BAD_ARG, "missing=%s", key);
        return ST_BAD_ARG;
    }
    if (text[0] == '\0') {
        err_set(err, ST_BAD_ARG, "int=%s", key);
        return ST_BAD_ARG;
    }
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        int digit;
        if (text[index] < '0' || text[index] > '9') {
            err_set(err, ST_BAD_ARG, "int=%s", key);
            return ST_BAD_ARG;
        }
        digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            err_set(err, ST_BAD_ARG, "range=%s", key);
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        err_set(err, ST_BAD_ARG, "range=%s", key);
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_name(const ParsedLine *line, const char *key, size_t limit,
                    char *dest, size_t cap, CliError *err)
{
    const char *text = lex_get(line, key);
    size_t length;
    if (text == NULL) {
        err_set(err, ST_BAD_ARG, "missing=%s", key);
        return ST_BAD_ARG;
    }
    length = strlen(text);
    if (length == 0 || length > limit || length >= cap) {
        err_set(err, ST_BAD_ARG, "name=%s", key);
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            err_set(err, ST_BAD_ARG, "name=%s", key);
            return ST_BAD_ARG;
        }
        dest[index] = (char)tolower((unsigned char)ch);
    }
    dest[length] = '\0';
    return ST_OK;
}
