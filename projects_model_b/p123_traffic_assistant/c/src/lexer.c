#include "common.h"

const char *st_text(StatusCode status)
{
    switch (status) {
    case ST_BAD_ARG:
        return "ERR ARG";
    case ST_RANGE:
        return "ERR RANGE";
    case ST_NOT_FOUND:
        return "ERR NOTFOUND";
    case ST_DUPLICATE:
        return "ERR DUP";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_NO_ROUTE:
        return "ERR NOROUTE";
    default:
        return "ERR SYNTAX";
    }
}

const Field *lex_find(const ParsedLine *parsed, const char *key)
{
    int i;
    for (i = 0; i < parsed->nfields; i++) {
        if (strcmp(parsed->fields[i].key, key) == 0) {
            return &parsed->fields[i];
        }
    }
    return NULL;
}

static void lex_upper(const char *src, char *dst, size_t cap)
{
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        dst[i] = (char)((ch >= 'a' && ch <= 'z') ? ch - 32 : ch);
        i++;
    }
    dst[i] = '\0';
}

static void lex_lower(const char *src, char *dst, size_t cap)
{
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        dst[i] = (char)((ch >= 'A' && ch <= 'Z') ? ch + 32 : ch);
        i++;
    }
    dst[i] = '\0';
}

StatusCode lex_parse_line(const char *line, ParsedLine *out)
{
    const char *cursor = line;
    bool first = true;
    out->nfields = 0;
    out->verb[0] = '\0';
    while (*cursor != '\0') {
        const char *start;
        size_t len;
        char word[64];
        char *eq;
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor++;
        }
        len = (size_t)(cursor - start);
        if (len == 0 || len >= sizeof(word)) {
            return ST_SYNTAX;
        }
        memcpy(word, start, len);
        word[len] = '\0';
        if (first) {
            if (len >= sizeof(out->verb)) {
                return ST_SYNTAX;
            }
            lex_upper(word, out->verb, sizeof(out->verb));
            first = false;
            continue;
        }
        eq = strchr(word, '=');
        if (eq == NULL || eq == word) {
            return ST_SYNTAX;
        }
        if (out->nfields >= LEX_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        lex_lower(word, out->fields[out->nfields].key,
                  sizeof(out->fields[out->nfields].key));
        {
            size_t vlen = strlen(eq + 1);
            if (vlen >= sizeof(out->fields[out->nfields].value)) {
                return ST_SYNTAX;
            }
            memcpy(out->fields[out->nfields].value, eq + 1, vlen + 1);
        }
        if (lex_find(out, out->fields[out->nfields].key) != NULL) {
            return ST_SYNTAX;
        }
        out->nfields++;
    }
    return first ? ST_SYNTAX : ST_OK;
}

StatusCode lex_int(const ParsedLine *parsed, const char *key, int64_t low,
                   int64_t high, bool required, int64_t fallback, int64_t *out)
{
    const Field *field = lex_find(parsed, key);
    const char *raw;
    size_t start = 0;
    size_t digits;
    size_t i;
    int64_t value = 0;
    if (field == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    raw = field->value;
    if (raw[0] == '-' && raw[1] != '\0') {
        start = 1;
    }
    digits = strlen(raw) - start;
    if (digits < 1 || digits > 12) {
        return ST_BAD_ARG;
    }
    for (i = start; i < strlen(raw); i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            return ST_BAD_ARG;
        }
    }
    {
        char buffer[24];
        size_t len = strlen(raw);
        if (len >= sizeof(buffer)) {
            return ST_BAD_ARG;
        }
        memcpy(buffer, raw, len + 1);
        value = (int64_t)strtoll(buffer, NULL, 10);
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_name(const ParsedLine *parsed, const char *key, bool node,
                    char *out, size_t cap)
{
    const Field *field = lex_find(parsed, key);
    size_t limit = node ? 16u : 24u;
    size_t i;
    if (field == NULL) {
        return ST_BAD_ARG;
    }
    if (strlen(field->value) < 1 || strlen(field->value) > limit) {
        return ST_BAD_ARG;
    }
    if (strlen(field->value) + 1 > cap) {
        return ST_BAD_ARG;
    }
    for (i = 0; field->value[i] != '\0'; i++) {
        char ch = field->value[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, field->value);
    return ST_OK;
}

StatusCode lex_enum(const ParsedLine *parsed, const char *key,
                    const char *const *allowed, int nallowed, bool required,
                    const char *fallback, char *out, size_t cap)
{
    const Field *field = lex_find(parsed, key);
    char value[24];
    int i;
    if (field == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        if (strlen(fallback) + 1 > cap) {
            return ST_BAD_ARG;
        }
        strcpy(out, fallback);
        return ST_OK;
    }
    lex_upper(field->value, value, sizeof(value));
    for (i = 0; i < nallowed; i++) {
        if (strcmp(value, allowed[i]) == 0) {
            if (strlen(value) + 1 > cap) {
                return ST_BAD_ARG;
            }
            strcpy(out, value);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
