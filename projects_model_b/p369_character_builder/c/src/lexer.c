#include "common.h"

const char *status_name(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_EXISTS: return "EXISTS";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_POLICY: return "POLICY";
    case ST_UNKNOWN: return "UNKNOWN";
    case ST_INTERNAL: return "INTERNAL";
    default: return "OK";
    }
}

static bool integer_token(const char *value) {
    if (*value == '-') ++value;
    if (*value == '\0') return false;
    while (*value != '\0') {
        if (!isdigit((unsigned char)*value)) return false;
        ++value;
    }
    return true;
}

static bool identifier_token(const char *value, size_t max_len) {
    size_t length = strlen(value);
    if (length == 0 || length > max_len) return false;
    for (size_t index = 0; index < length; ++index) {
        char ch = value[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

StatusCode lex_parse(const char *line, char *command, size_t command_size, Args *args) {
    char work[WORK_MAX + 1];
    size_t length = strlen(line);
    if (length > WORK_MAX) return ST_SYNTAX;
    size_t begin = 0;
    while (line[begin] != '\0' && isspace((unsigned char)line[begin])) ++begin;
    if (line[begin] == '\0' || line[begin] == '#') {
        command[0] = '\0';
        args->count = 0;
        return ST_OK;
    }
    snprintf(work, sizeof(work), "%s", line);
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL || strlen(token) >= command_size) return ST_SYNTAX;
    snprintf(command, command_size, "%s", token);
    for (size_t index = 0; command[index] != '\0'; ++index) {
        command[index] = (char)toupper((unsigned char)command[index]);
        if (!isupper((unsigned char)command[index]) &&
            !isdigit((unsigned char)command[index]) && command[index] != '_') {
            return ST_SYNTAX;
        }
    }
    args->count = 0;
    token = strtok(NULL, " \t\r\n\v\f");
    while (token != NULL) {
        if (args->count >= MAX_ARGS) return ST_SYNTAX;
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        char *key = token;
        *equals = '\0';
        const char *value = equals + 1;
        if (strlen(key) >= ARG_KEY || strlen(value) >= ARG_VALUE) return ST_SYNTAX;
        for (size_t index = 0; key[index] != '\0'; ++index) {
            key[index] = (char)tolower((unsigned char)key[index]);
        }
        if (!islower((unsigned char)key[0])) return ST_SYNTAX;
        for (size_t index = 0; key[index] != '\0'; ++index) {
            if (!islower((unsigned char)key[index]) &&
                !isdigit((unsigned char)key[index]) && key[index] != '_') return ST_SYNTAX;
        }
        for (int index = 0; index < args->count; ++index) {
            if (strcmp(args->pairs[index].key, key) == 0) return ST_SYNTAX;
        }
        snprintf(args->pairs[args->count].key, ARG_KEY, "%s", key);
        snprintf(args->pairs[args->count].value, ARG_VALUE, "%s", value);
        args->count++;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return ST_OK;
}

bool lex_has(const Args *args, const char *key) { return lex_get(args, key) != NULL; }

const char *lex_get(const Args *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->pairs[index].key, key) == 0) return args->pairs[index].value;
    }
    return NULL;
}

StatusCode lex_require(const Args *args, const char *const *required, int required_count,
                       const char *const *optional, int optional_count) {
    for (int index = 0; index < args->count; ++index) {
        bool allowed = false;
        for (int key = 0; key < required_count; ++key) {
            allowed = allowed || strcmp(args->pairs[index].key, required[key]) == 0;
        }
        for (int key = 0; key < optional_count; ++key) {
            allowed = allowed || strcmp(args->pairs[index].key, optional[key]) == 0;
        }
        if (!allowed) return ST_BAD_ARG;
    }
    for (int key = 0; key < required_count; ++key) {
        if (!lex_has(args, required[key])) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_int(const Args *args, const char *key, int64_t low, int64_t high,
                  int64_t *value) {
    const char *text = lex_get(args, key);
    if (text == NULL || !integer_token(text)) return ST_BAD_ARG;
    bool negative = text[0] == '-';
    int64_t number = 0;
    for (size_t index = negative ? 1 : 0; text[index] != '\0'; ++index) {
        int digit = text[index] - '0';
        if (number > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        number = number * 10 + digit;
    }
    if (negative) number = -number;
    if (number < low || number > high) return ST_BAD_ARG;
    *value = number;
    return ST_OK;
}

StatusCode lex_enum(const Args *args, const char *key, const char *const *choices,
                    int choice_count, int *selected) {
    const char *text = lex_get(args, key);
    if (text == NULL || strlen(text) >= ARG_VALUE) return ST_BAD_ARG;
    char upper[ARG_VALUE];
    snprintf(upper, sizeof(upper), "%s", text);
    for (size_t index = 0; upper[index] != '\0'; ++index) {
        upper[index] = (char)toupper((unsigned char)upper[index]);
    }
    for (int index = 0; index < choice_count; ++index) {
        if (strcmp(upper, choices[index]) == 0) {
            *selected = index;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_identifier(const Args *args, const char *key, size_t max_len, char *value,
                          size_t value_size) {
    const char *text = lex_get(args, key);
    if (text == NULL || !identifier_token(text, max_len) || strlen(text) >= value_size) {
        return ST_BAD_ARG;
    }
    snprintf(value, value_size, "%s", text);
    return ST_OK;
}
