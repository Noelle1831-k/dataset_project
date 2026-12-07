#include "common.h"

static bool key_char(char ch)
{
    return isalpha((unsigned char)ch) || ch == '_';
}

static bool name_char(char ch)
{
    unsigned char raw = (unsigned char)ch;
    return isalnum(raw) || ch == '-' || ch == '_';
}

static bool key_in_list(const char *key, const char *const *list, int n)
{
    int i = 0;
    while (i < n) {
        if (strcmp(key, list[i]) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

StatusCode lex_parse_line(const char *line, LexParsed *parsed)
{
    char tokens[MAX_TOKENS][MAX_VALUE_LEN];
    int count = 0;
    const char *cursor = line;

    while (*cursor) {
        while (*cursor && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (!*cursor) {
            break;
        }
        const char *start = cursor;
        while (*cursor && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        size_t len = (size_t)(cursor - start);
        if (len >= MAX_VALUE_LEN || count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        memcpy(tokens[count], start, len);
        tokens[count][len] = '\0';
        count += 1;
    }
    if (count == 0) {
        return ST_SYNTAX;
    }
    for (const char *p = tokens[0]; *p; p += 1) {
        if (!isalpha((unsigned char)*p)) {
            return ST_SYNTAX;
        }
    }
    if (strlen(tokens[0]) >= MAX_KEY_LEN) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; tokens[0][i]; i += 1) {
        parsed->command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    parsed->command[strlen(tokens[0])] = '\0';
    parsed->nfields = 0;

    for (int i = 1; i < count; i += 1) {
        char *eq = strchr(tokens[i], '=');
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        const char *key = tokens[i];
        const char *value = eq + 1;
        if (*key == '\0' || *value == '\0') {
            return ST_SYNTAX;
        }
        if (strlen(key) >= MAX_KEY_LEN || strlen(value) >= MAX_VALUE_LEN) {
            return ST_SYNTAX;
        }
        for (const char *p = key; *p; p += 1) {
            if (!key_char(*p)) {
                return ST_SYNTAX;
            }
        }
        for (int j = 0; j < parsed->nfields; j += 1) {
            if (strcmp(parsed->keys[j], key) == 0) {
                return ST_SYNTAX;
            }
        }
        if (parsed->nfields >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        strcpy(parsed->keys[parsed->nfields], key);
        strcpy(parsed->values[parsed->nfields], value);
        parsed->nfields += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_name(const char *text, char *out)
{
    size_t len = strlen(text);
    if (len < 1 || len > MAX_NAME_LEN) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; i += 1) {
        char lowered = (char)tolower((unsigned char)text[i]);
        if (!name_char(lowered)) {
            return ST_BAD_ARG;
        }
        out[i] = lowered;
    }
    out[len] = '\0';
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out)
{
    size_t len = strlen(text);
    if (len < 1 || len > MAX_NAME_LEN) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; i += 1) {
        if (!name_char(text[i])) {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    if (*text == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (const char *p = text; *p; p += 1) {
        if (!isdigit((unsigned char)*p)) {
            return ST_BAD_ARG;
        }
        int64_t digit = *p - '0';
        if (value > (high - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (value < low) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

const char *lex_field(const LexParsed *parsed, const char *key)
{
    for (int i = 0; i < parsed->nfields; i += 1) {
        if (strcmp(parsed->keys[i], key) == 0) {
            return parsed->values[i];
        }
    }
    return NULL;
}

bool lex_has(const LexParsed *parsed, const char *key)
{
    return lex_field(parsed, key) != NULL;
}

StatusCode lex_require(const LexParsed *parsed, const char *const *required, int nreq,
                       const char *const *optional, int nopt)
{
    for (int i = 0; i < nreq; i += 1) {
        if (!lex_has(parsed, required[i])) {
            return ST_SYNTAX;
        }
    }
    for (int i = 0; i < parsed->nfields; i += 1) {
        if (!key_in_list(parsed->keys[i], required, nreq)
            && !key_in_list(parsed->keys[i], optional, nopt)) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
