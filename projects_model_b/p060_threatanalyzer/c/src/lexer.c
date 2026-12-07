#include "common.h"

const char *st_name(StatusCode code) {
    switch (code) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_BAD_VALUE: return "VALUE";
    case ST_EXISTS: return "EXISTS";
    case ST_LOCKED: return "LOCKED";
    case ST_RANGE: return "RANGE";
    default: return "SYNTAX";
    }
}

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (count >= max_tokens) return -1;
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        if (*cursor != '\0') *cursor++ = '\0';
    }
    return count;
}

StatusCode lex_split_kv(char *token, char **key, char **value) {
    char *mark = strchr(token, '=');
    if (mark == NULL || mark == token) return ST_SYNTAX;
    *mark = '\0';
    *key = token;
    *value = mark + 1;
    if (**value == '\0' || strchr(*value, '=') != NULL) return ST_SYNTAX;
    return ST_OK;
}

StatusCode lex_fields(char **tokens, int count, char **keys, char **values, int *out_count) {
    int used = 0;
    for (int index = 0; index < count; index++) {
        if (used >= FIELD_MAX || lex_split_kv(tokens[index], &keys[used], &values[used]) != ST_OK) return ST_SYNTAX;
        for (int other = 0; other < used; other++) if (strcmp(keys[other], keys[used]) == 0) return ST_SYNTAX;
        used++;
    }
    *out_count = used;
    return ST_OK;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    if (*cursor == '-') cursor++;
    if (*cursor == '\0') return ST_BAD_VALUE;
    for (const char *digit = cursor; *digit != '\0'; digit++) if (!isdigit((unsigned char)*digit)) return ST_BAD_VALUE;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0' || (int64_t)value < low || (int64_t)value > high) return ST_BAD_VALUE;
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_parse_id(const char *text) {
    size_t length = strlen(text);
    if (length < 2 || length > 7 || text[0] != 'T') return ST_BAD_VALUE;
    for (size_t index = 1; index < length; index++) if (!isdigit((unsigned char)text[index])) return ST_BAD_VALUE;
    return ST_OK;
}

StatusCode lex_comparison(char *token, char **key, int *op, char **value) {
    char *mark = strpbrk(token, "<>=");
    if (mark == NULL || mark == token) return ST_SYNTAX;
    char *rest;
    if (*mark == '=') { *op = CMP_EQ; rest = mark + 1; }
    else if (mark[1] == '=') { *op = (*mark == '>') ? CMP_GE : CMP_LE; rest = mark + 2; }
    else { *op = (*mark == '>') ? CMP_GT : CMP_LT; rest = mark + 1; }
    if (*rest == '\0') return ST_SYNTAX;
    *mark = '\0';
    *key = token;
    *value = rest;
    return ST_OK;
}
