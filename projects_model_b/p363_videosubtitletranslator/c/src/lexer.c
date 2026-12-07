#include "common.h"

static bool lex_name_ok(const char *text)
{
    size_t i;
    if (!text || !*text) {
        return false;
    }
    if (strlen(text) > KEY_MAX) {
        return false;
    }
    for (i = 0; text[i]; i++) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return false;
        }
    }
    return true;
}

static bool lex_digits_ok(const char *text)
{
    size_t i;
    if (!text || !*text) {
        return false;
    }
    for (i = 0; text[i]; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return false;
        }
    }
    return true;
}

const char *st_code(StatusCode status)
{
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_ARG: return "ARG";
    case ST_RANGE: return "RANGE";
    case ST_DUP: return "DUP";
    case ST_NOT_FOUND: return "NOTFOUND";
    case ST_STATE: return "STATE";
    case ST_EMPTY: return "EMPTY";
    default: return "OK";
    }
}

StatusCode lex_parse_line(const char *raw, Line *out)
{
    char work[1024];
    char *tokens[16];
    int ntok = 0;
    int i;
    char *p;
    if (!raw || strlen(raw) >= sizeof(work)) {
        return ST_SYNTAX;
    }
    strcpy(work, raw);
    p = work;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }
        if (ntok >= 16) {
            return ST_SYNTAX;
        }
        tokens[ntok++] = p;
        while (*p && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    if (ntok == 0) {
        return ST_SYNTAX;
    }
    memset(out, 0, sizeof(*out));
    if (strlen(tokens[0]) > KEY_MAX) {
        return ST_SYNTAX;
    }
    strcpy(out->verb, tokens[0]);
    for (i = 0; out->verb[i]; i++) {
        out->verb[i] = (char)toupper((unsigned char)out->verb[i]);
    }
    if (!lex_name_ok(out->verb)) {
        return ST_SYNTAX;
    }
    for (i = 1; i < ntok; i++) {
        char *eq = strchr(tokens[i], '=');
        char *second;
        if (out->nfields >= MAX_FIELDS || !eq || eq == tokens[i]) {
            return ST_SYNTAX;
        }
        second = strchr(eq + 1, '=');
        if (second) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        if (!lex_name_ok(tokens[i]) || strlen(eq + 1) > VAL_MAX ||
            !*(eq + 1)) {
            return ST_SYNTAX;
        }
        {
            int j;
            for (j = 0; j < out->nfields; j++) {
                if (strcmp(out->fields[j].key, tokens[i]) == 0) {
                    return ST_SYNTAX;
                }
            }
        }
        strcpy(out->fields[out->nfields].key, tokens[i]);
        strcpy(out->fields[out->nfields].value, eq + 1);
        out->nfields++;
    }
    return ST_OK;
}

const char *lex_field(const Line *line, const char *key)
{
    int i;
    for (i = 0; i < line->nfields; i++) {
        if (strcmp(line->fields[i].key, key) == 0) {
            return line->fields[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out)
{
    char buffer[24];
    int64_t value;
    if (!raw || !lex_digits_ok(raw) || strlen(raw) > 12) {
        return ST_ARG;
    }
    strcpy(buffer, raw);
    value = strtoll(buffer, NULL, 10);
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_word(const char *raw, size_t low_len, size_t high_len,
                          char *out, size_t out_size)
{
    size_t i;
    size_t length;
    if (!raw) {
        return ST_ARG;
    }
    length = strlen(raw);
    if (length < low_len || length > high_len || length >= out_size) {
        return ST_ARG;
    }
    for (i = 0; i < length; i++) {
        if (!(raw[i] >= 'a' && raw[i] <= 'z') &&
            !(raw[i] >= '0' && raw[i] <= '9') && raw[i] != '_') {
            return ST_ARG;
        }
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_parse_enum(const char *raw, const char *const *allowed, int count,
                          char *out, size_t out_size)
{
    int i;
    if (!raw) {
        return ST_ARG;
    }
    for (i = 0; i < count; i++) {
        if (strcmp(raw, allowed[i]) == 0) {
            if (strlen(raw) >= out_size) {
                return ST_ARG;
            }
            strcpy(out, raw);
            return ST_OK;
        }
    }
    return ST_ARG;
}

StatusCode lex_has_only(const Line *line, const char *const *allowed, int count)
{
    int i;
    for (i = 0; i < line->nfields; i++) {
        int j;
        bool known = false;
        for (j = 0; j < count; j++) {
            if (strcmp(line->fields[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_require(const Line *line, const char *const *names, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (lex_field(line, names[i]) == NULL) {
            return ST_ARG;
        }
    }
    return ST_OK;
}
