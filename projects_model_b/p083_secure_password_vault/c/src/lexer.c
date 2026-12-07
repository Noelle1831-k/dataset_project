#include "common.h"

const char *status_code(StatusCode status) {
    if (status == ST_BAD_ARG) return "ARG";
    if (status == ST_BAD_SYNTAX) return "SYNTAX";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_EMPTY) return "EMPTY";
    if (status == ST_EXISTS) return "EXISTS";
    return "ARG";
}

static bool lex_id_char(char ch) {
    return isalnum((unsigned char)ch) || ch == '_' || ch == '-';
}

bool lex_valid_id(const char *value) {
    size_t length = value ? strlen(value) : 0;
    if (length < 1 || length > 32) return false;
    for (size_t i = 0; i < length; ++i) if (!lex_id_char(value[i])) return false;
    return true;
}

bool lex_valid_vault(const char *value) {
    size_t length = value ? strlen(value) : 0;
    if (length < 1 || length > 24) return false;
    for (size_t i = 0; i < length; ++i) if (!lex_id_char(value[i])) return false;
    return true;
}

bool lex_valid_service(const char *value) {
    size_t length = value ? strlen(value) : 0;
    if (length < 1 || length > 48) return false;
    for (size_t i = 0; i < length; ++i) {
        if (value[i] < 33 || value[i] > 126 || value[i] == '=') return false;
    }
    return true;
}

bool lex_valid_secret(const char *value) {
    size_t length = value ? strlen(value) : 0;
    if (length < 1 || length > 64) return false;
    for (size_t i = 0; i < length; ++i) {
        if (value[i] < 33 || value[i] > 126) return false;
    }
    return true;
}

bool lex_parse_bounded(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (!text || !*text) return false;
    size_t pos = text[0] == '-' ? 1 : 0;
    if (text[pos] == '\0') return false;
    for (size_t i = pos; text[i]; ++i) if (!isdigit((unsigned char)text[i])) return false;
    if (strlen(text) - pos > 12) return false;
    int64_t value = 0;
    for (size_t i = pos; text[i]; ++i) value = value * 10 + (text[i] - '0');
    if (pos == 1) value = -value;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

const char *arg_get(const Args *args, const char *key) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) return args->values[i];
    }
    return NULL;
}

static bool add_arg(Args *args, const char *key, const char *value) {
    if (args->count >= MAX_ARGS || strlen(key) >= 32 || strlen(value) >= 128) return false;
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) return false;
    }
    snprintf(args->keys[args->count], 32, "%s", key);
    snprintf(args->values[args->count], 128, "%s", value);
    args->count += 1;
    return true;
}

StatusCode lex_tokenize(const char *line, char *command, Args *args) {
    char work[4096];
    args->count = 0;
    if (strlen(line) >= sizeof(work)) return ST_BAD_SYNTAX;
    strcpy(work, line);
    char *token = strtok(work, " \t\r\n\v\f");
    if (!token || strlen(token) >= 32) return ST_BAD_SYNTAX;
    for (size_t i = 0; token[i]; ++i) {
        if (!isalpha((unsigned char)token[i])) return ST_BAD_SYNTAX;
        command[i] = (char)toupper((unsigned char)token[i]);
    }
    command[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *split = strchr(token, '=');
        if (!split) return ST_BAD_SYNTAX;
        *split = '\0';
        char *key = token;
        char *value = split + 1;
        if (!*key || !*value) return ST_BAD_SYNTAX;
        for (char *p = key; *p; ++p) {
            if (!isalnum((unsigned char)*p) && *p != '_') return ST_BAD_SYNTAX;
        }
        if (!add_arg(args, key, value)) return ST_BAD_SYNTAX;
    }
    return ST_OK;
}
