#include "common.h"

static void set_error(char *error, size_t cap, const char *message) {
    if (cap > 0) {
        snprintf(error, cap, "%s", message);
    }
}

static void set_key_error(char *error, size_t cap, const char *code, const char *key) {
    if (cap > 0) {
        snprintf(error, cap, "%s key=%s", code, key);
    }
}

static bool parse_integer_text(const char *value, int64_t *number) {
    const char *cursor = value;
    bool negative = false;
    int64_t total = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        ++cursor;
    }
    if (*cursor == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        total = total * 10 + (*cursor - '0');
        if (total > 1000000000000000LL) {
            return false;
        }
        ++cursor;
    }
    *number = negative ? -total : total;
    return true;
}

StatusCode lex_parse_line(char *line, char *command, size_t command_cap,
                          Fields *fields, char *error, size_t error_cap) {
    char *token;
    fields->count = 0;
    token = strtok(line, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (strlen(token) >= command_cap) {
        set_error(error, error_cap, "ERR SYNTAX command");
        return ST_SYNTAX;
    }
    snprintf(command, command_cap, "%s", token);
    for (size_t i = 0; command[i] != '\0'; ++i) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *cut = strchr(token, '=');
        Field *field;
        if (cut == NULL || cut == token || cut[1] == '\0') {
            snprintf(error, error_cap, "ERR SYNTAX token=%s", token);
            return ST_SYNTAX;
        }
        if (fields->count >= FIELD_MAX) {
            set_error(error, error_cap, "ERR SYNTAX too_many_fields");
            return ST_SYNTAX;
        }
        field = &fields->items[fields->count];
        if ((size_t)(cut - token) >= KEY_MAX || strlen(cut + 1) >= VALUE_MAX) {
            set_error(error, error_cap, "ERR SYNTAX field_length");
            return ST_SYNTAX;
        }
        snprintf(field->key, KEY_MAX, "%.*s", (int)(cut - token), token);
        snprintf(field->value, VALUE_MAX, "%s", cut + 1);
        for (size_t i = 0; field->key[i] != '\0'; ++i) {
            field->key[i] = (char)tolower((unsigned char)field->key[i]);
        }
        for (int i = 0; i < fields->count; ++i) {
            if (strcmp(fields->items[i].key, field->key) == 0) {
                snprintf(error, error_cap, "ERR ARG duplicate=%s", field->key);
                return ST_BAD_ARG;
            }
        }
        fields->count += 1;
    }
    return ST_OK;
}

const Field *lex_field(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; ++i) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return &fields->items[i];
        }
    }
    return NULL;
}

StatusCode lex_check_allowed(const Fields *fields, const char *const allowed[],
                             int allowed_count, char *error, size_t error_cap) {
    for (int i = 0; i < fields->count; ++i) {
        bool found = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(fields->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            set_key_error(error, error_cap, "ERR ARG", fields->items[i].key);
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require_fields(const Fields *fields, const char *const required[],
                              int required_count, char *error, size_t error_cap) {
    for (int i = 0; i < required_count; ++i) {
        if (lex_field(fields, required[i]) == NULL) {
            set_key_error(error, error_cap, "ERR ARG", required[i]);
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int_field(const Fields *fields, const char *key,
                               int64_t low, int64_t high, int64_t *out,
                               char *error, size_t error_cap) {
    const Field *field = lex_field(fields, key);
    int64_t number;
    if (field == NULL || !parse_integer_text(field->value, &number)) {
        set_key_error(error, error_cap, "ERR TYPE", key);
        return ST_TYPE;
    }
    if (number < low || number > high) {
        set_key_error(error, error_cap, "ERR RANGE", key);
        return ST_RANGE;
    }
    *out = number;
    return ST_OK;
}

StatusCode lex_parse_id_field(const Fields *fields, const char *key,
                              char *out, size_t out_cap,
                              char *error, size_t error_cap) {
    const Field *field = lex_field(fields, key);
    const char *value;
    size_t length;
    if (field == NULL) {
        set_key_error(error, error_cap, "ERR ARG", key);
        return ST_BAD_ARG;
    }
    value = field->value;
    length = strlen(value);
    if (length == 0 || length >= out_cap || length > 24) {
        set_error(error, error_cap, "ERR ARG key=id");
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)value[i];
        if (isalnum(ch)) {
            continue;
        }
        if (i > 0 && (ch == '_' || ch == '-')) {
            continue;
        }
        set_error(error, error_cap, "ERR ARG key=id");
        return ST_BAD_ARG;
    }
    snprintf(out, out_cap, "%s", value);
    return ST_OK;
}

StatusCode lex_parse_enum_field(const Fields *fields, const char *key,
                                const char *const allowed[], int allowed_count,
                                char *out, size_t out_cap,
                                char *error, size_t error_cap) {
    const Field *field = lex_field(fields, key);
    char lowered[VALUE_MAX];
    size_t length;
    if (field == NULL) {
        set_key_error(error, error_cap, "ERR TYPE", key);
        return ST_TYPE;
    }
    length = strlen(field->value);
    if (length >= sizeof(lowered)) {
        set_key_error(error, error_cap, "ERR TYPE", key);
        return ST_TYPE;
    }
    for (size_t i = 0; i <= length; ++i) {
        lowered[i] = (char)tolower((unsigned char)field->value[i]);
    }
    for (int i = 0; i < allowed_count; ++i) {
        if (strcmp(lowered, allowed[i]) == 0) {
            snprintf(out, out_cap, "%s", lowered);
            return ST_OK;
        }
    }
    set_key_error(error, error_cap, "ERR TYPE", key);
    return ST_TYPE;
}
