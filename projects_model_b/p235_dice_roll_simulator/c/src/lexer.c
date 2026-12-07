#include "common.h"

const char *status_error(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ERR ARG";
        case ST_BAD_SYNTAX: return "ERR SYNTAX";
        case ST_RANGE: return "ERR RANGE";
        case ST_STATE: return "ERR STATE";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        default: return "";
    }
}

static bool ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static void lowercase(char *text) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

StatusCode lex_tokenize(const char *line, Command *out) {
    const char *cursor = line;
    size_t len = 0;
    out->argc = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_BAD_SYNTAX;
    }
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (len >= MAX_KEY) {
            return ST_BAD_SYNTAX;
        }
        out->name[len++] = (char)toupper((unsigned char)*cursor);
        cursor++;
    }
    out->name[len] = '\0';
    for (;;) {
        char buffer[MAX_TOKEN];
        size_t blen = 0;
        char *eq = NULL;
        Token *token = NULL;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (blen + 1 >= sizeof(buffer)) {
                return ST_BAD_SYNTAX;
            }
            buffer[blen++] = *cursor++;
        }
        buffer[blen] = '\0';
        eq = strchr(buffer, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            return ST_BAD_SYNTAX;
        }
        *eq = '\0';
        if (buffer[0] == '\0' || eq[1] == '\0' || strlen(buffer) > MAX_KEY) {
            return ST_BAD_SYNTAX;
        }
        for (size_t i = 0; buffer[i] != '\0'; i++) {
            if (!ascii_letter(buffer[i])) {
                return ST_BAD_SYNTAX;
            }
        }
        if (out->argc >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        token = &out->args[out->argc];
        strcpy(token->key, buffer);
        lowercase(token->key);
        strcpy(token->raw, eq + 1);
        for (int i = 0; i < out->argc; i++) {
            if (strcmp(out->args[i].key, token->key) == 0) {
                return ST_BAD_ARG;
            }
        }
        out->argc++;
    }
    return ST_OK;
}

StatusCode lex_decode_uint(const char *raw, int64_t lo, int64_t hi, int64_t *out) {
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_SYNTAX;
    }
    for (size_t i = 0; raw[i] != '\0'; i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            return ST_BAD_SYNTAX;
        }
        value = value * 10 + (raw[i] - '0');
        if (value > hi) {
            return ST_RANGE;
        }
    }
    if (value < lo) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_check_keys(const Command *cmd, const char *const *allowed, int count) {
    for (int i = 0; i < cmd->argc; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(cmd->args[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_get_int(const Command *cmd, const char *key, int64_t lo, int64_t hi,
                       bool *present, int64_t *value) {
    *present = false;
    for (int i = 0; i < cmd->argc; i++) {
        if (strcmp(cmd->args[i].key, key) == 0) {
            *present = true;
            return lex_decode_uint(cmd->args[i].raw, lo, hi, value);
        }
    }
    return ST_OK;
}
