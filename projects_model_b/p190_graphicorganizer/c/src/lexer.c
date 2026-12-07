#include "common.h"

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_BOUNDS: return "BOUNDS";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "OK";
    }
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t start = (text && text[0] == '-') ? 1 : 0;
    if (!text || text[start] == '\0') return ST_BAD_ARG;
    for (size_t i = start; text[i] != '\0'; ++i)
        if (!isdigit((unsigned char)text[i])) return ST_BAD_ARG;
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || !end || *end != '\0' || value < low || value > high)
        return ST_BAD_ARG;
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_decode_word(const char *text, size_t max_len, char *out) {
    size_t len = text ? strlen(text) : 0;
    if (len == 0 || len > max_len || len > 24) return ST_BAD_ARG;
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '.' && ch != '-')
            return ST_BAD_ARG;
    }
    memcpy(out, text, len + 1);
    return ST_OK;
}

const char *lex_fields_get(const FieldMap *fields, const char *key) {
    for (int i = 0; i < fields->count; ++i)
        if (strcmp(fields->items[i].key, key) == 0) return fields->items[i].value;
    return NULL;
}

bool lex_fields_has(const FieldMap *fields, const char *key) {
    return lex_fields_get(fields, key) != NULL;
}

StatusCode lex_parse_line(char *line, char command[24], FieldMap *fields) {
    fields->count = 0;
    command[0] = '\0';
    char *token = strtok(line, " \t\r\n");
    if (!token) return ST_OK;
    size_t len = strlen(token);
    if (len >= 24) return ST_SYNTAX;
    for (size_t i = 0; i < len; ++i) {
        if (!isalpha((unsigned char)token[i])) return ST_SYNTAX;
        command[i] = (char)toupper((unsigned char)token[i]);
    }
    command[len] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq = strchr(token, '=');
        if (!eq || eq == token || eq[1] == '\0' || strchr(eq + 1, '=')) return ST_SYNTAX;
        if (fields->count >= 16) return ST_SYNTAX;
        *eq = '\0';
        if (strlen(token) >= 24 || strlen(eq + 1) >= 48) return ST_SYNTAX;
        Field *field = &fields->items[fields->count];
        for (size_t i = 0; token[i] != '\0'; ++i)
            field->key[i] = (char)tolower((unsigned char)token[i]);
        field->key[strlen(token)] = '\0';
        strcpy(field->value, eq + 1);
        for (int i = 0; i < fields->count; ++i)
            if (strcmp(fields->items[i].key, field->key) == 0) return ST_SYNTAX;
        fields->count += 1;
    }
    return ST_OK;
}

StatusCode lex_fields_require(const FieldMap *fields, const char *const *allowed,
                              const char *const *required) {
    for (int i = 0; i < fields->count; ++i) {
        bool known = false;
        for (size_t j = 0; allowed[j] != NULL; ++j)
            if (strcmp(fields->items[i].key, allowed[j]) == 0) known = true;
        if (!known) return ST_BAD_ARG;
    }
    for (size_t j = 0; required[j] != NULL; ++j)
        if (!lex_fields_has(fields, required[j])) return ST_BAD_ARG;
    return ST_OK;
}
