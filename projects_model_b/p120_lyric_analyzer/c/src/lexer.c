#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_LIMIT: return "LIMIT";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "SYNTAX";
    }
}

static char ascii_lower(char ch) {
    if (ch >= 'A' && ch <= 'Z') return (char)(ch - 'A' + 'a');
    return ch;
}

StatusCode lex_parse_line(const char *line, char *verb, FieldMap *map, bool *present) {
    size_t length = strlen(line);
    char work[LINE_BUFFER];
    if (length >= sizeof(work)) return ST_SYNTAX;
    strcpy(work, line);
    char *start = work;
    char *finish = work + length;
    while (start < finish && isspace((unsigned char)*start)) start++;
    while (finish > start && isspace((unsigned char)*(finish - 1))) finish--;
    *finish = '\0';
    map->count = 0;
    *present = (start < finish);
    if (!*present) { verb[0] = '\0'; return ST_OK; }
    char *token = strtok(start, " \t\r\n");
    if (token == NULL || strlen(token) > 15) return ST_SYNTAX;
    for (size_t i = 0; token[i] != '\0'; i++) verb[i] = (char)toupper((unsigned char)token[i]);
    verb[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if ((size_t)(equals - token) > MAX_KEY_LEN) return ST_BAD_ARG;
        if (strlen(equals + 1) > MAX_FIELD_VALUE) return ST_BAD_ARG;
        if (map->count >= MAX_FIELDS) return ST_BAD_ARG;
        Field *field = &map->items[map->count];
        size_t key_len = (size_t)(equals - token);
        for (size_t i = 0; i < key_len; i++) field->key[i] = ascii_lower(token[i]);
        field->key[key_len] = '\0';
        strcpy(field->value, equals + 1);
        for (int i = 0; i < map->count; i++) {
            if (strcmp(map->items[i].key, field->key) == 0) return ST_BAD_ARG;
        }
        map->count++;
    }
    return ST_OK;
}

static const Field *find_field(const FieldMap *map, const char *name) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->items[i].key, name) == 0) return &map->items[i];
    }
    return NULL;
}

StatusCode lex_text_arg(const FieldMap *map, const char *name, bool required,
                        size_t limit, char *out, size_t cap) {
    const Field *field = find_field(map, name);
    if (field == NULL) return required ? ST_BAD_ARG : ST_OK;
    size_t length = strlen(field->value);
    if (length == 0 || length > limit || length + 1 > cap) return ST_BAD_ARG;
    for (size_t i = 0; i < length; i++) {
        char ch = field->value[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') return ST_BAD_ARG;
    }
    strcpy(out, field->value);
    return ST_OK;
}

StatusCode lex_int_arg(const FieldMap *map, const char *name, int64_t low, int64_t high,
                       bool required, int64_t fallback, int64_t *out) {
    const Field *field = find_field(map, name);
    if (field == NULL) {
        *out = fallback;
        return required ? ST_BAD_ARG : ST_OK;
    }
    if (field->value[0] == '\0') return ST_BAD_ARG;
    int64_t number = 0;
    for (size_t i = 0; field->value[i] != '\0'; i++) {
        char ch = field->value[i];
        if (ch < '0' || ch > '9') return ST_BAD_ARG;
        number = number * 10 + (ch - '0');
        if (number > high) return ST_BAD_ARG;
    }
    if (number < low) return ST_BAD_ARG;
    *out = number;
    return ST_OK;
}

StatusCode lex_allowed_arg(const FieldMap *map, const char *name, const char *const *allowed,
                           int count, bool required, char *out, size_t cap) {
    const Field *field = find_field(map, name);
    if (field == NULL) {
        out[0] = '\0';
        return required ? ST_BAD_ARG : ST_OK;
    }
    size_t length = strlen(field->value);
    if (length + 1 > cap) return ST_BAD_ARG;
    for (size_t i = 0; i < length; i++) out[i] = ascii_lower(field->value[i]);
    out[length] = '\0';
    for (int i = 0; i < count; i++) {
        if (strcmp(out, allowed[i]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode lex_reject_unknown(const FieldMap *map, const char *const *allowed, int count) {
    for (int i = 0; i < map->count; i++) {
        bool known = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(map->items[i].key, allowed[j]) == 0) { known = true; break; }
        }
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}
