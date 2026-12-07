#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "RUN_NOT_FOUND";
    case ST_EMPTY: return "UNDO_EMPTY";
    case ST_BAD_SYNTAX: return "BAD_SYNTAX";
    case ST_BAD_VALUE: return "BAD_VALUE";
    case ST_NO_ACTIVE: return "NO_ACTIVE";
    case ST_GAME_OVER: return "GAME_OVER";
    case ST_BOUNDS: return "BOUNDS";
    case ST_OCCUPIED: return "OCCUPIED";
    case ST_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
    default: return "BAD_SYNTAX";
    }
}

const char *arg_get(const Args *args, const char *key) {
    int index;
    for (index = 0; index < args->count; index++) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

StatusCode lex_ensure_keys(const Args *args, const char *const *allowed, int count) {
    int index;
    int slot;
    for (index = 0; index < args->count; index++) {
        bool known = false;
        for (slot = 0; slot < count; slot++) {
            if (strcmp(args->keys[index], allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static bool key_valid(const char *key) {
    size_t index;
    if (key[0] == '\0' || !islower((unsigned char)key[0])) {
        return false;
    }
    for (index = 1; key[index] != '\0'; index++) {
        unsigned char ch = (unsigned char)key[index];
        if (!islower(ch) && !isdigit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool command_valid(const char *command) {
    size_t index;
    if (command[0] == '\0' || !isalpha((unsigned char)command[0])) {
        return false;
    }
    for (index = 1; command[index] != '\0'; index++) {
        unsigned char ch = (unsigned char)command[index];
        if (!isupper(ch) && !isdigit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

int lex_line(char *raw, char *command, Args *args, StatusCode *status) {
    char *token;
    size_t index;
    command[0] = '\0';
    args->count = 0;
    *status = ST_OK;
    token = strtok(raw, " \t\r\n\v\f");
    if (token == NULL) {
        return 0;
    }
    if (strlen(token) >= 32) {
        *status = ST_BAD_SYNTAX;
        return 0;
    }
    strcpy(command, token);
    for (index = 0; command[index] != '\0'; index++) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (!command_valid(command)) {
        *status = ST_BAD_SYNTAX;
        return 0;
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *separator = strchr(token, '=');
        char key[32];
        char value[64];
        if (separator == NULL || args->count >= MAX_ARGS) {
            *status = ST_BAD_SYNTAX;
            return 0;
        }
        *separator = '\0';
        if (strlen(separator + 1) >= sizeof(value) || strlen(token) >= sizeof(key)) {
            *status = ST_BAD_SYNTAX;
            return 0;
        }
        strcpy(key, token);
        strcpy(value, separator + 1);
        if (!key_valid(key) || value[0] == '\0' || arg_get(args, key) != NULL) {
            *status = ST_BAD_SYNTAX;
            return 0;
        }
        strcpy(args->keys[args->count], key);
        strcpy(args->values[args->count], value);
        args->count++;
    }
    return 1;
}

StatusCode lex_int(const Args *args, const char *key, bool required, int64_t fallback,
                   int64_t low, int64_t high, int64_t *value, bool *present) {
    const char *raw = arg_get(args, key);
    size_t start;
    size_t index;
    int64_t parsed;
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *value = fallback;
        *present = false;
        return ST_OK;
    }
    start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start >= strlen(raw)) {
        return ST_BAD_VALUE;
    }
    for (index = start; raw[index] != '\0'; index++) {
        if (!isdigit((unsigned char)raw[index])) {
            return ST_BAD_VALUE;
        }
    }
    errno = 0;
    parsed = (int64_t)strtoll(raw, NULL, 10);
    if (errno == ERANGE || parsed < low || parsed > high) {
        return ST_BAD_VALUE;
    }
    *value = parsed;
    *present = true;
    return ST_OK;
}

StatusCode lex_enum(const Args *args, const char *key, const char *const *choices,
                    int count, bool required, char *value) {
    const char *raw = arg_get(args, key);
    int index;
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        value[0] = '\0';
        return ST_OK;
    }
    for (index = 0; index < count; index++) {
        if (strcmp(raw, choices[index]) == 0) {
            strcpy(value, raw);
            return ST_OK;
        }
    }
    return ST_BAD_VALUE;
}
