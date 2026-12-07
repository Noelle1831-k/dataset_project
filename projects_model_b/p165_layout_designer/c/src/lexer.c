#include "common.h"

static bool valid_command(const char *value) {
    size_t length = strlen(value);
    size_t index;
    if (length < 2 || length > 16) {
        return false;
    }
    if (!isupper((unsigned char)value[0])) {
        return false;
    }
    for (index = 1; index < length; ++index) {
        char ch = value[index];
        if (!isupper((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool valid_key(const char *value) {
    size_t length = strlen(value);
    size_t index;
    if (length == 0 || length > 16) {
        return false;
    }
    if (!islower((unsigned char)value[0])) {
        return false;
    }
    for (index = 1; index < length; ++index) {
        char ch = value[index];
        if (!islower((unsigned char)ch) && !isdigit((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

StatusCode lex_decode(const char *line, Lexed *out) {
    char work[LINE_MAX_BYTES];
    char *token;
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        return ST_BAD_SYNTAX;
    }
    memcpy(work, line, length + 1);
    out->fields.count = 0;
    token = strtok(work, " \t\r\n\f\v");
    if (token == NULL || !valid_command(token)) {
        return ST_BAD_SYNTAX;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n\f\v")) != NULL) {
        char *equals = strchr(token, '=');
        Field *field;
        if (equals == NULL) {
            return ST_BAD_SYNTAX;
        }
        *equals = '\0';
        if (!valid_key(token) || equals[1] == '\0') {
            return ST_BAD_SYNTAX;
        }
        if (out->fields.count >= FIELD_MAX) {
            return ST_BAD_SYNTAX;
        }
        if (fld_has(&out->fields, token)) {
            return ST_BAD_SYNTAX;
        }
        field = &out->fields.entries[out->fields.count];
        snprintf(field->key, sizeof(field->key), "%s", token);
        if (strlen(equals + 1) >= sizeof(field->value)) {
            return ST_BAD_SYNTAX;
        }
        snprintf(field->value, sizeof(field->value), "%s", equals + 1);
        out->fields.count += 1;
    }
    return ST_OK;
}

const char *fld_get(const Fields *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (strcmp(fields->entries[index].key, key) == 0) {
            return fields->entries[index].value;
        }
    }
    return NULL;
}

bool fld_has(const Fields *fields, const char *key) {
    return fld_get(fields, key) != NULL;
}

StatusCode lex_check_keys(const Fields *fields, const char *const *required, size_t req_count,
                          const char *const *optional, size_t opt_count) {
    int index;
    size_t key_index;
    for (index = 0; index < fields->count; ++index) {
        bool allowed = false;
        for (key_index = 0; key_index < req_count; ++key_index) {
            if (strcmp(fields->entries[index].key, required[key_index]) == 0) {
                allowed = true;
            }
        }
        for (key_index = 0; key_index < opt_count; ++key_index) {
            if (strcmp(fields->entries[index].key, optional[key_index]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    for (key_index = 0; key_index < req_count; ++key_index) {
        if (!fld_has(fields, required[key_index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *value, i64 *out) {
    size_t length = strlen(value);
    size_t start = value[0] == '-' ? 1 : 0;
    size_t index;
    i64 number = 0;
    if (strlen(value) == 0 || start >= length || length - start > 6) {
        return ST_BAD_ARG;
    }
    for (index = start; index < length; ++index) {
        if (!isdigit((unsigned char)value[index])) {
            return ST_BAD_ARG;
        }
        number = number * 10 + (value[index] - '0');
    }
    if (start == 1) {
        number = -number;
    }
    if (number < -999999 || number > 999999) {
        return ST_BAD_ARG;
    }
    *out = number;
    return ST_OK;
}

StatusCode lex_parse_id(const char *value, char out[ID_MAX + 1]) {
    size_t length = strlen(value);
    size_t index;
    if (length == 0 || length > ID_MAX) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        char ch = value[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, ID_MAX + 1, "%s", value);
    return ST_OK;
}

StatusCode lex_parse_kind(const char *value, char out[KIND_MAX]) {
    if (strcmp(value, "box") != 0 && strcmp(value, "text") != 0 && strcmp(value, "image") != 0) {
        return ST_BAD_ARG;
    }
    snprintf(out, KIND_MAX, "%s", value);
    return ST_OK;
}

StatusCode lex_parse_target(const char *value, int *scope, char operand[ID_MAX + 1]) {
    const char *colon;
    if (strcmp(value, "all") == 0) {
        *scope = 0;
        operand[0] = '\0';
        return ST_OK;
    }
    colon = strchr(value, ':');
    if (colon == NULL || colon == value) {
        return ST_BAD_ARG;
    }
    if (strncmp(value, "kind:", 5) == 0) {
        *scope = 1;
        return lex_parse_kind(colon + 1, operand);
    }
    if (strncmp(value, "id:", 3) == 0) {
        *scope = 2;
        return lex_parse_id(colon + 1, operand);
    }
    return ST_BAD_ARG;
}

const char *status_code(StatusCode status) {
    switch (status) {
    case ST_BAD_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_ID_EXISTS: return "ID_EXISTS";
    case ST_RANGE: return "RANGE";
    default: return "SYNTAX";
    }
}
