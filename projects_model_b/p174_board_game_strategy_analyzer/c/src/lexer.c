#include "common.h"
const char *st_text(StatusCode code) {
    if (code == ST_BAD_ARG) return "ERR ARG";
    if (code == ST_NOT_FOUND) return "ERR NOT_FOUND";
    if (code == ST_EMPTY) return "ERR EMPTY";
    if (code == ST_DOMAIN) return "ERR DOMAIN";
    if (code == ST_SYNTAX) return "ERR SYNTAX";
    if (code == ST_UNKNOWN) return "ERR UNKNOWN";
    return "ERR INTERNAL";
}
void text_upper(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; ++i) text[i] = (char)toupper((unsigned char)text[i]);
}
int lex_parse_int(const char *text, int64_t *value) {
    size_t i = 0;
    char *end = NULL;
    long long parsed;
    if (text == NULL || text[0] == '\0') return ST_BAD_ARG;
    if (text[0] == '+' || text[0] == '-') i = 1;
    if (text[i] == '\0') return ST_BAD_ARG;
    for (; text[i] != '\0'; ++i) if (!isdigit((unsigned char)text[i])) return ST_BAD_ARG;
    parsed = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0') return ST_BAD_ARG;
    *value = (int64_t)parsed;
    return ST_OK;
}
int lex_parse_line(char *line, char *verb, Fields *fields) {
    char *token = strtok(line, " \t\r\n");
    fields->count = 0;
    verb[0] = '\0';
    if (token == NULL) return ST_OK;
    snprintf(verb, TEXT_MAX, "%s", token);
    text_upper(verb);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *eq = strchr(token, '=');
        Field *slot;
        int j;
        if (eq == NULL || eq == token || eq[1] == '\0' || fields->count == FIELD_MAX) return ST_SYNTAX;
        slot = &fields->fields[fields->count];
        if ((size_t)(eq - token) >= KEY_MAX || strlen(eq + 1) >= VALUE_MAX) return ST_SYNTAX;
        memcpy(slot->key, token, (size_t)(eq - token));
        slot->key[eq - token] = '\0';
        snprintf(slot->value, VALUE_MAX, "%s", eq + 1);
        for (j = 0; slot->key[j] != '\0'; ++j) slot->key[j] = (char)tolower((unsigned char)slot->key[j]);
        for (j = 0; j < fields->count; ++j) if (strcmp(fields->fields[j].key, slot->key) == 0) return ST_SYNTAX;
        fields->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}
const char *lex_value(const Fields *fields, const char *key) {
    int i;
    for (i = 0; i < fields->count; ++i) if (strcmp(fields->fields[i].key, key) == 0) return fields->fields[i].value;
    return NULL;
}
int lex_require(const Fields *fields, const char *const *names, int count) {
    int i, j, found;
    for (i = 0; i < fields->count; ++i) {
        found = 0;
        for (j = 0; j < count; ++j) if (strcmp(fields->fields[i].key, names[j]) == 0) found = 1;
        if (!found) return ST_BAD_ARG;
    }
    for (j = 0; j < count; ++j) if (lex_value(fields, names[j]) == NULL) return ST_BAD_ARG;
    return ST_OK;
}
