#include "common.h"

const char *st_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE_ID";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNKNOWN_CMD: return "UNKNOWN_COMMAND";
        case ST_UNKNOWN_ARG: return "UNKNOWN_ARG";
    }
    return "BAD_ARG";
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out) {
    char buffer[LINE_CAP];
    char *token;
    char *equals;
    size_t length = strlen(raw);
    if (length >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, raw);
    out->command[0] = '\0';
    out->argc = 0;
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; token[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)token[i])) {
            return ST_SYNTAX;
        }
    }
    for (size_t i = 0; token[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (strlen(token) >= ARG_KEY_CAP || strlen(equals + 1) > ARG_VALUE_CAP - 1) {
            return ST_SYNTAX;
        }
        for (size_t i = 0; token[i] != '\0'; ++i) {
            token[i] = (char)tolower((unsigned char)token[i]);
        }
        for (int i = 0; i < out->argc; ++i) {
            if (strcmp(out->keys[i], token) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(out->keys[out->argc], token);
        strcpy(out->values[out->argc], equals + 1);
        out->argc += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_int64(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    size_t start = 0;
    int64_t value = 0;
    if (length == 0 || length > 12) {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == length) {
        return ST_BAD_ARG;
    }
    for (size_t i = start; i < length; ++i) {
        if (!isdigit((unsigned char)text[i])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

int lex_has(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; ++i) {
        if (strcmp(parsed->keys[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *lex_value(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; ++i) {
        if (strcmp(parsed->keys[i], key) == 0) {
            return parsed->values[i];
        }
    }
    return NULL;
}

StatusCode lex_require(const ParsedLine *parsed, const char **keys, int count) {
    for (int i = 0; i < count; ++i) {
        if (!lex_has(parsed, keys[i])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_reject_unknown(const ParsedLine *parsed, const char **allowed, int count) {
    for (int i = 0; i < parsed->argc; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(parsed->keys[i], allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_UNKNOWN_ARG;
        }
    }
    return ST_OK;
}
