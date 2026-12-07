#include "common.h"

const char *lex_status_name(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_LIMIT: return "LIMIT";
    case ST_SYNTAX: return "SYNTAX";
    default: return "OK";
    }
}

StatusCode lex_parse(Command *cmd, const char *line) {
    char buffer[LINE_CAP];
    char *token;
    if (strlen(line) >= sizeof(buffer)) return ST_SYNTAX;
    strcpy(buffer, line);
    memset(cmd, 0, sizeof(*cmd));
    token = strtok(buffer, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(cmd->verb)) return ST_SYNTAX;
    strcpy(cmd->verb, token);
    for (size_t i = 0; cmd->verb[i] != '\0'; ++i) {
        cmd->verb[i] = (char)toupper((unsigned char)cmd->verb[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return ST_SYNTAX;
        if (cmd->nargs >= MAX_ARGS) return ST_SYNTAX;
        *equals = '\0';
        if (strlen(token) >= sizeof(cmd->keys[0]) ||
            strlen(equals + 1) >= sizeof(cmd->values[0])) return ST_SYNTAX;
        for (int i = 0; i < cmd->nargs; ++i) {
            if (strcmp(cmd->keys[i], token) == 0) return ST_SYNTAX;
        }
        strcpy(cmd->keys[cmd->nargs], token);
        for (size_t i = 0; cmd->keys[cmd->nargs][i] != '\0'; ++i) {
            cmd->keys[cmd->nargs][i] = (char)tolower((unsigned char)cmd->keys[cmd->nargs][i]);
        }
        strcpy(cmd->values[cmd->nargs], equals + 1);
        cmd->nargs += 1;
    }
    return ST_OK;
}

const char *lex_arg(const Command *cmd, const char *key) {
    for (int i = 0; i < cmd->nargs; ++i) {
        if (strcmp(cmd->keys[i], key) == 0) return cmd->values[i];
    }
    return NULL;
}

StatusCode lex_arg_text(const Command *cmd, const char *key, char *out, size_t cap) {
    const char *value = lex_arg(cmd, key);
    if (value == NULL || strlen(value) >= cap) return ST_BAD_ARG;
    strcpy(out, value);
    return ST_OK;
}

StatusCode lex_arg_int(const Command *cmd, const char *key, int64_t low,
                       int64_t high, bool has_default, int64_t fallback,
                       int64_t *out) {
    const char *raw = lex_arg(cmd, key);
    int64_t value = 0;
    size_t cursor = 0;
    bool negative = false;
    if (raw == NULL) {
        if (!has_default) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    if (raw[0] == '-') {
        negative = true;
        cursor = 1;
    }
    if (raw[cursor] == '\0') return ST_BAD_ARG;
    for (; raw[cursor] != '\0'; ++cursor) {
        char digit = raw[cursor];
        int64_t numeric;
        if (digit < '0' || digit > '9') return ST_BAD_ARG;
        numeric = digit - '0';
        if (value > (INT64_MAX - numeric) / 10) return ST_BAD_ARG;
        value = value * 10 + numeric;
    }
    if (negative) value = -value;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_hex(const char *raw, char out[7]) {
    size_t start;
    if (raw == NULL) return ST_BAD_ARG;
    start = (raw[0] == '#') ? 1 : 0;
    if (strlen(raw) - start != 6) return ST_BAD_ARG;
    for (size_t i = 0; i < 6; ++i) {
        unsigned char c = (unsigned char)raw[start + i];
        if (!isxdigit(c)) return ST_BAD_ARG;
        out[i] = (char)toupper(c);
    }
    out[6] = '\0';
    return ST_OK;
}

bool lex_valid_id(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > 16) return false;
    for (size_t i = 0; i < length; ++i) {
        char c = value[i];
        if (!isalnum((unsigned char)c) && c != '_' && c != '-') return false;
    }
    return true;
}

bool lex_valid_name(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > 32) return false;
    for (size_t i = 0; i < length; ++i) {
        char c = value[i];
        if (!isalnum((unsigned char)c) && c != '_' && c != '-') return false;
    }
    return true;
}

StatusCode lex_hex_rgb(const char *code, int *r, int *g, int *b) {
    int values[3] = {0, 0, 0};
    for (int channel = 0; channel < 3; ++channel) {
        for (int half = 0; half < 2; ++half) {
            char c = code[channel * 2 + half];
            int digit;
            if (c >= '0' && c <= '9') digit = c - '0';
            else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
            else return ST_BAD_ARG;
            values[channel] = values[channel] * 16 + digit;
        }
    }
    *r = values[0];
    *g = values[1];
    *b = values[2];
    return ST_OK;
}
