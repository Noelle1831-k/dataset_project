#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_COMMAND: return "COMMAND";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}

int lex_has(const Fields *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return 1;
        }
    }
    return 0;
}

StatusCode lex_line(const char *line, Lexed *out) {
    char work[4096];
    char *parts[8];
    char *cursor;
    char *start;
    int count = 0;
    int index;
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    work[strcspn(work, "\r\n")] = '\0';
    out->empty = false;
    out->fields.count = 0;
    cursor = work;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        out->empty = true;
        out->command[0] = '\0';
        return ST_OK;
    }
    while (*cursor != '\0') {
        if (count == 7) {
            return ST_SYNTAX;
        }
        start = cursor;
        parts[count++] = start;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
    }
    if (strlen(parts[0]) > LEX_COMMAND_MAX) {
        return ST_SYNTAX;
    }
    for (index = 0; parts[0][index] != '\0'; index++) {
        if (!isalpha((unsigned char)parts[0][index])) {
            return ST_SYNTAX;
        }
        out->command[index] = (char)toupper((unsigned char)parts[0][index]);
    }
    out->command[index] = '\0';
    for (index = 1; index < count; index++) {
        char *token = parts[index];
        char *equals = strchr(token, '=');
        size_t key_length;
        size_t value_length;
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equals - token);
        value_length = strlen(equals + 1);
        if (key_length == 0 || key_length > LEX_KEY_MAX ||
            value_length > LEX_VALUE_MAX) {
            return ST_SYNTAX;
        }
        for (size_t pos = 0; pos < key_length; pos++) {
            if (!islower((unsigned char)token[pos])) {
                return ST_SYNTAX;
            }
        }
        *equals = '\0';
        if (lex_has(&out->fields, token)) {
            return ST_SYNTAX;
        }
        Field *field = &out->fields.items[out->fields.count];
        strcpy(field->key, token);
        strcpy(field->value, equals + 1);
        out->fields.count++;
    }
    return ST_OK;
}

StatusCode lex_int(const Fields *fields, const char *key, int64_t fallback,
                   int64_t *out) {
    const char *raw = NULL;
    size_t pos = 0;
    bool negative = false;
    int64_t value = 0;
    int64_t ceiling;
    StatusCode status;
    if (!lex_has(fields, key)) {
        *out = fallback;
        return ST_OK;
    }
    status = lex_field(fields, key, &raw);
    if (status != ST_OK) {
        return status;
    }
    if (raw[pos] == '+' || raw[pos] == '-') {
        negative = raw[pos] == '-';
        pos++;
    }
    if (raw[pos] == '\0') {
        return ST_BAD_ARG;
    }
    ceiling = negative ? 2147483648LL : 2147483647LL;
    for (; raw[pos] != '\0'; pos++) {
        int digit;
        if (!isdigit((unsigned char)raw[pos])) {
            return ST_BAD_ARG;
        }
        digit = raw[pos] - '0';
        if (value > (ceiling - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_field(const Fields *fields, const char *key, const char **out) {
    int index;
    for (index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            const char *value = fields->items[index].value;
            size_t length = strlen(value);
            if (length == 0 || length > 32) {
                return ST_BAD_ARG;
            }
            for (size_t pos = 0; pos < length; pos++) {
                unsigned char ch = (unsigned char)value[pos];
                if (!isalnum(ch) && ch != '_' && ch != '-') {
                    return ST_BAD_ARG;
                }
            }
            *out = value;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_allowed(const Fields *fields, const char *const *names, int count) {
    int index;
    for (index = 0; index < fields->count; index++) {
        int accepted = 0;
        for (int name = 0; name < count; name++) {
            if (strcmp(fields->items[index].key, names[name]) == 0) {
                accepted = 1;
                break;
            }
        }
        if (!accepted) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
