#include "common.h"

static int lex_valid_key(const char *key) {
    size_t length = strlen(key);
    size_t index = 0;
    if (length == 0 || length > 12) return 0;
    for (index = 0; index < length; index += 1) {
        char ch = key[index];
        if (!isalpha((unsigned char)ch) && ch != '_') return 0;
    }
    return 1;
}

int lex_field_index(const ParsedLine *parsed, const char *key) {
    int index = 0;
    for (index = 0; index < parsed->field_count; index += 1) {
        if (strcmp(parsed->fields[index].key, key) == 0) return index;
    }
    return -1;
}

int lex_parse_line(const char *line, ParsedLine *out) {
    char buffer[2048];
    char *token = NULL;
    memset(out, 0, sizeof(*out));
    snprintf(buffer, sizeof(buffer), "%s", line);
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        out->blank = 1;
        return ST_OK;
    }
    if (strlen(token) >= sizeof(out->command)) return ST_SYNTAX;
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (size_t pos = 0; out->command[pos] != '\0'; pos += 1) {
        out->command[pos] = (char)toupper((unsigned char)out->command[pos]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        if (out->field_count >= DOM_MAX_FIELDS) return ST_SYNTAX;
        *equals = '\0';
        if (!lex_valid_key(token) || equals[1] == '\0') return ST_SYNTAX;
        if (strlen(equals + 1) >= sizeof(out->fields[0].value)) return ST_SYNTAX;
        if (lex_field_index(out, token) >= 0) return ST_SYNTAX;
        snprintf(out->fields[out->field_count].key, sizeof(out->fields[0].key), "%s", token);
        snprintf(out->fields[out->field_count].value, sizeof(out->fields[0].value), "%s", equals + 1);
        out->field_count += 1;
    }
    return ST_OK;
}

int lex_require_fields(const ParsedLine *parsed, const char *const *keys, int count) {
    int index = 0;
    for (index = 0; index < count; index += 1) {
        if (lex_field_index(parsed, keys[index]) < 0) return ST_BAD_ARG;
    }
    return ST_OK;
}

int lex_reject_extra(const ParsedLine *parsed, const char *const *allowed, int count) {
    int index = 0;
    int pos = 0;
    for (index = 0; index < parsed->field_count; index += 1) {
        int known = 0;
        for (pos = 0; pos < count; pos += 1) {
            if (strcmp(parsed->fields[index].key, allowed[pos]) == 0) known = 1;
        }
        if (!known) return ST_SYNTAX;
    }
    return ST_OK;
}

int lex_int_field(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                  int64_t *out) {
    int index = lex_field_index(parsed, key);
    const char *raw = NULL;
    size_t length = 0;
    size_t pos = 0;
    int64_t value = 0;
    if (index < 0) return ST_BAD_ARG;
    raw = parsed->fields[index].value;
    if (*raw == '+') raw += 1;
    length = strlen(raw);
    if (length == 0 || length > 9) return ST_BAD_ARG;
    for (pos = 0; pos < length; pos += 1) {
        if (raw[pos] < '0' || raw[pos] > '9') return ST_BAD_ARG;
    }
    value = strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

const char *lex_text_field(const ParsedLine *parsed, const char *key) {
    int index = lex_field_index(parsed, key);
    if (index < 0) return NULL;
    return parsed->fields[index].value;
}
