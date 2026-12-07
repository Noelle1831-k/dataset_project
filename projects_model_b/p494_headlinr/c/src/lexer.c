#include "common.h"

static int read_token(char **cursor, char *out, size_t size) {
    char *p = *cursor;
    while (*p != '\0' && isspace((unsigned char)*p)) p++;
    if (*p == '\0') {
        *cursor = p;
        return 0;
    }
    size_t length = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (length + 1 < size) out[length++] = *p;
        p++;
    }
    out[length] = '\0';
    *cursor = p;
    return 1;
}

bool lex_slug(const char *value) {
    if (value == NULL || value[0] == '\0' || strlen(value) > SLUG_MAX) return false;
    if (!islower((unsigned char)value[0]) && !isdigit((unsigned char)value[0])) return false;
    for (const char *p = value; *p != '\0'; p++) {
        if (!islower((unsigned char)*p) && !isdigit((unsigned char)*p) && *p != '_' && *p != '-') return false;
    }
    return true;
}

bool lex_integer(const char *value, int64_t low, int64_t high, int64_t *out) {
    if (value == NULL || value[0] == '\0') return false;
    int64_t number = 0;
    for (const char *p = value; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p)) return false;
        number = number * 10 + (*p - '0');
        if (number > high) return false;
    }
    if (number < low) return false;
    *out = number;
    return true;
}

const char *lex_field(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->field_count; index++) {
        if (strcmp(parsed->fields[index].key, key) == 0) return parsed->fields[index].value;
    }
    return NULL;
}

StatusCode lex_parse_line(const char *line, Parsed *parsed) {
    memset(parsed, 0, sizeof(*parsed));
    char copy[LINE_MAX_CHARS];
    size_t length = strlen(line);
    if (length >= sizeof(copy)) return parsed->status = ST_BAD_ARG;
    strcpy(copy, line);
    char token[128];
    char *cursor = copy;
    if (!read_token(&cursor, token, sizeof(token))) return parsed->status = ST_EMPTY;
    size_t command_length = strlen(token);
    if (command_length >= sizeof(parsed->command)) return parsed->status = ST_BAD_ARG;
    for (size_t index = 0; index < command_length; index++) {
        parsed->command[index] = (char)toupper((unsigned char)token[index]);
    }
    parsed->command[command_length] = '\0';
    while (read_token(&cursor, token, sizeof(token))) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0'
            || strchr(equals + 1, '=') != NULL || parsed->field_count >= MAX_FIELDS) {
            return parsed->status = ST_BAD_ARG;
        }
        *equals = '\0';
        Field *field = &parsed->fields[parsed->field_count];
        if (strlen(token) >= sizeof(field->key) || strlen(equals + 1) >= sizeof(field->value)) {
            return parsed->status = ST_BAD_ARG;
        }
        for (int prior = 0; prior < parsed->field_count; prior++) {
            if (strcmp(parsed->fields[prior].key, token) == 0) return parsed->status = ST_BAD_ARG;
        }
        strcpy(field->key, token);
        strcpy(field->value, equals + 1);
        parsed->field_count++;
    }
    parsed->status = ST_OK;
    return parsed->status;
}
