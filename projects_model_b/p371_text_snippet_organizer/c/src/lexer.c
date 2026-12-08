#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_EXISTS: return "EXISTS";
    case ST_FULL: return "FULL";
    default: return "SYNTAX";
    }
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    char buffer[MAX_LINE];
    char *token;
    if (strlen(line) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, line);
    out->argc = 0;
    token = strtok(buffer, " \t\r\n");
    if (token == NULL || !isalpha((unsigned char)token[0])) {
        return ST_SYNTAX;
    }
    size_t length = strlen(token);
    if (length >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < length; ++index) {
        int ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != '_') {
            return ST_SYNTAX;
        }
        out->command[index] = (char)toupper(ch);
    }
    out->command[length] = '\0';
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || out->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (*key == '\0' || *value == '\0' || !isalpha((unsigned char)key[0])) {
            return ST_SYNTAX;
        }
        size_t key_len = strlen(key);
        size_t value_len = strlen(value);
        if (key_len >= sizeof(out->keys[0]) || value_len >= sizeof(out->values[0])) {
            return ST_SYNTAX;
        }
        for (size_t index = 0; index < key_len; ++index) {
            int ch = (unsigned char)key[index];
            if (!isalnum(ch) && ch != '_') {
                return ST_SYNTAX;
            }
            out->keys[out->argc][index] = (char)tolower(ch);
        }
        out->keys[out->argc][key_len] = '\0';
        strcpy(out->values[out->argc], value);
        for (int index = 0; index < out->argc; ++index) {
            if (strcmp(out->keys[index], out->keys[out->argc]) == 0) {
                return ST_ARG;
            }
        }
        out->argc += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->argc; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

bool lex_has(const ParsedLine *line, const char *key) {
    return lex_value(line, key) != NULL;
}

StatusCode lex_require(const ParsedLine *line, const char *const *required,
                       int required_count, const char *const *optional,
                       int optional_count) {
    for (int index = 0; index < line->argc; ++index) {
        bool allowed = false;
        for (int item = 0; item < required_count; ++item) {
            if (strcmp(line->keys[index], required[item]) == 0) {
                allowed = true;
            }
        }
        for (int item = 0; item < optional_count; ++item) {
            if (strcmp(line->keys[index], optional[item]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_ARG;
        }
    }
    for (int item = 0; item < required_count; ++item) {
        if (!lex_has(line, required[item])) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int(const ParsedLine *line, const char *key,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *out) {
    const char *raw = lex_value(line, key);
    if (raw == NULL) {
        *out = fallback;
        return ST_OK;
    }
    while (raw[0] == '0' && raw[1] != '\0') {
        raw += 1;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 9) {
        return ST_ARG;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return ST_ARG;
        }
        value = value * 10 + (raw[index] - '0');
    }
    if (value < low || value > high) {
        return ST_ARG;
    }
    *out = value;
    return ST_OK;
}
