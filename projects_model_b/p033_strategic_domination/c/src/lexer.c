#include "common.h"

const char *lex_trim(char *text) {
    if (text == NULL) return "";
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) start++;
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) end--;
    *end = '\0';
    return start;
}

bool lex_valid_id(const char *value) {
    size_t n = value == NULL ? 0 : strlen(value);
    if (n < 1 || n > 16) return false;
    for (size_t i = 0; i < n; i++) {
        char c = value[i];
        if (!(islower((unsigned char)c) || isdigit((unsigned char)c) || c == '_' || c == '-')) return false;
    }
    return true;
}

bool lex_valid_faction(const char *value) {
    size_t n = value == NULL ? 0 : strlen(value);
    if (n < 1 || n > 16) return false;
    for (size_t i = 0; i < n; i++) {
        char c = value[i];
        if (!(isalnum((unsigned char)c) || c == '_' || c == '-')) return false;
    }
    return true;
}

bool lex_decode_int(const char *raw, int64_t *out) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > 12) return false;
    int start = raw[0] == '-' ? 1 : 0;
    if (raw[start] == '\0') return false;
    int64_t value = 0;
    for (int i = start; raw[i] != '\0'; i++) {
        if (!isdigit((unsigned char)raw[i])) return false;
        value = value * 10 + (raw[i] - '0');
    }
    *out = raw[0] == '-' ? -value : value;
    return true;
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out) {
    if (raw == NULL || out == NULL) return ST_INTERNAL;
    char buffer[LEX_MAX_LINE + 1];
    strcpy(buffer, raw);
    const char *text = lex_trim(buffer);
    if (strlen(text) > LEX_MAX_LINE) return ST_SYNTAX;
    if (*text == '\0') return ST_SYNTAX;
    char work[LEX_MAX_LINE + 1];
    strcpy(work, text);
    out->npairs = 0;
    char *save = NULL;
    char *token = strtok_r(work, " \t\r\n", &save);
    if (token == NULL || strchr(token, '=') != NULL || strlen(token) > 16) return ST_SYNTAX;
    for (size_t i = 0; token[i] != '\0'; i++) if (!isalpha((unsigned char)token[i])) return ST_SYNTAX;
    strcpy(out->verb, token);
    for (size_t i = 0; out->verb[i] != '\0'; i++) out->verb[i] = (char)toupper((unsigned char)out->verb[i]);
    while ((token = strtok_r(NULL, " \t\r\n", &save)) != NULL) {
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || out->npairs >= LEX_MAX_PAIRS) return ST_SYNTAX;
        *eq = '\0';
        const char *key = token, *value = eq + 1;
        if (*key == '\0' || strlen(key) > 16 || *value == '\0') return ST_BAD_ARG;
        for (size_t i = 0; key[i] != '\0'; i++) if (!(islower((unsigned char)key[i]) || key[i] == '_')) return ST_BAD_ARG;
        if (lex_has(out, key) || strlen(value) > LEX_MAX_LINE) return ST_BAD_ARG;
        strcpy(out->keys[out->npairs], key);
        strcpy(out->values[out->npairs], value);
        out->npairs++;
    }
    return ST_OK;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->npairs; i++) if (strcmp(line->keys[i], key) == 0) return line->values[i];
    return NULL;
}

bool lex_has(const ParsedLine *line, const char *key) { return lex_value(line, key) != NULL; }

void lex_without_key(ParsedLine *dst, const ParsedLine *src, const char *key) {
    *dst = *src;
    dst->npairs = 0;
    for (int i = 0; i < src->npairs; i++) if (strcmp(src->keys[i], key) != 0) {
        strcpy(dst->keys[dst->npairs], src->keys[i]);
        strcpy(dst->values[dst->npairs], src->values[i]);
        dst->npairs++;
    }
}

const char *sts_name(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "ARG";
    case ST_SYNTAX: return "SYNTAX";
    case ST_RANGE: return "RANGE";
    case ST_DUPLICATE: return "DUP";
    case ST_NOT_FOUND: return "NOTFOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_STATE: return "STATE";
    case ST_FULL: return "FULL";
    case ST_CMD: return "CMD";
    default: return "INTERNAL";
    }
}
