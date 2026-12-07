#include "common.h"

#define MAX_INT_VALUE INT64_C(1000000000)
#define PARSE_BUF 2048

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_FULL: return "FULL";
        case ST_RANGE: return "RANGE";
        case ST_SYNTAX: return "SYNTAX";
        default: return "OK";
    }
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    size_t length = 0;
    int64_t value = 0;
    bool negative = false;
    if (raw == NULL || raw[0] == '\0') {
        return ST_SYNTAX;
    }
    length = strlen(raw);
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == length) {
        return ST_SYNTAX;
    }
    for (; index < length; ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return ST_SYNTAX;
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_INT_VALUE) {
            return ST_RANGE;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_ident(const char *raw) {
    size_t index = 0;
    size_t length = 0;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(raw);
    if (length < 1 || length >= MAX_ID) {
        return ST_BAD_ARG;
    }
    for (; index < length; ++index) {
        char ch = raw[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_pair(const char *raw, int64_t low, int64_t high,
                    int64_t *first, int64_t *second) {
    const char *mark = NULL;
    size_t left_length = 0;
    char left[MAX_VALUE];
    if (raw == NULL) {
        return ST_SYNTAX;
    }
    mark = strchr(raw, 'x');
    if (mark == NULL || strchr(mark + 1, 'x') != NULL) {
        return ST_SYNTAX;
    }
    left_length = (size_t)(mark - raw);
    if (left_length == 0 || left_length >= sizeof(left)) {
        return ST_SYNTAX;
    }
    memcpy(left, raw, left_length);
    left[left_length] = '\0';
    {
        StatusCode status = lex_int(left, low, high, first);
        if (status != ST_OK) {
            return status;
        }
    }
    return lex_int(mark + 1, low, high, second);
}

const char *lex_get(const Command *command, const char *key) {
    int index = 0;
    for (; index < command->field_count; ++index) {
        if (strcmp(command->keys[index], key) == 0) {
            return command->values[index];
        }
    }
    return NULL;
}

bool lex_has(const Command *command, const char *key) {
    return lex_get(command, key) != NULL;
}

StatusCode lex_parse_line(const char *line, Command *command) {
    char buffer[PARSE_BUF];
    char *token = NULL;
    int token_count = 0;
    memset(command, 0, sizeof(*command));
    if (strlen(line) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, line);
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        command->blank = true;
        return ST_OK;
    }
    if (strlen(token) >= sizeof(command->name)) {
        return ST_SYNTAX;
    }
    strcpy(command->name, token);
    for (token_count = 0; command->name[token_count] != '\0'; ++token_count) {
        command->name[token_count] = (char)toupper((unsigned char)command->name[token_count]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = NULL;
        size_t key_len = 0;
        int field = command->field_count;
        if (field >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        key_len = (size_t)(equals - token);
        if (key_len >= MAX_KEY || strlen(equals + 1) >= MAX_VALUE) {
            return ST_SYNTAX;
        }
        memcpy(command->keys[field], token, key_len);
        command->keys[field][key_len] = '\0';
        for (size_t pos = 0; pos < key_len; ++pos) {
            command->keys[field][pos] = (char)tolower((unsigned char)command->keys[field][pos]);
        }
        strcpy(command->values[field], equals + 1);
        for (int prior = 0; prior < field; ++prior) {
            if (strcmp(command->keys[prior], command->keys[field]) == 0) {
                return ST_SYNTAX;
            }
        }
        command->field_count += 1;
    }
    return ST_OK;
}

static bool csv_has(const char *csv, const char *key) {
    char copy[160];
    char *item = NULL;
    if (csv == NULL) {
        return false;
    }
    strcpy(copy, csv);
    item = strtok(copy, ",");
    while (item != NULL) {
        if (strcmp(item, key) == 0) {
            return true;
        }
        item = strtok(NULL, ",");
    }
    return false;
}

StatusCode lex_require(const Command *command, const char *required,
                       const char *optional) {
    char copy[160];
    char *item = NULL;
    for (int index = 0; index < command->field_count; ++index) {
        if (!csv_has(required, command->keys[index]) &&
            !csv_has(optional, command->keys[index])) {
            return ST_SYNTAX;
        }
    }
    if (required == NULL) {
        return ST_OK;
    }
    strcpy(copy, required);
    item = strtok(copy, ",");
    while (item != NULL) {
        if (!lex_has(command, item)) {
            return ST_SYNTAX;
        }
        item = strtok(NULL, ",");
    }
    return ST_OK;
}
