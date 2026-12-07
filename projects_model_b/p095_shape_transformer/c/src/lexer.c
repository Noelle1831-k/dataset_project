#include "common.h"

static bool lex_known_command(const char *name) {
    static const char *const commands[] = {
        "REGISTER", "TRANSFORM", "REMOVE", "ROLLBACK",
        "INSPECT", "FILTER", "REPORT", "EXIT", "QUIT"
    };
    const int count = (int)(sizeof(commands) / sizeof(commands[0]));
    for (int i = 0; i < count; ++i) {
        if (strcmp(name, commands[i]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > 19) {
        return ST_BAD_ARG;
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (raw[start] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (size_t i = start; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (raw[i] - '0');
    }
    if (raw[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_line(const char *line, Command *out, char error[8]) {
    char text[512];
    size_t length = strlen(line);
    if (length >= sizeof(text)) {
        strcpy(error, "SYNTAX");
        return ST_BAD_ARG;
    }
    memcpy(text, line, length + 1);
    size_t first = 0;
    while (text[first] != '\0' && isspace((unsigned char)text[first])) {
        ++first;
    }
    size_t last = length;
    while (last > first && isspace((unsigned char)text[last - 1])) {
        --last;
    }
    if (first == last) {
        return ST_EMPTY;
    }
    memmove(text, text + first, last - first);
    text[last - first] = '\0';
    char *cursor = text;
    char *token = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor != '\0') {
        *cursor = '\0';
        cursor++;
    }
    for (size_t i = 0; token[i] != '\0'; ++i) {
        token[i] = (char)toupper((unsigned char)token[i]);
    }
    if (!lex_known_command(token)) {
        strcpy(error, "CMD");
        return ST_BAD_ARG;
    }
    strncpy(out->name, token, CMD_NAME_MAX - 1);
    out->name[CMD_NAME_MAX - 1] = '\0';
    out->argc = 0;
    while (true) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL || out->argc >= LEX_MAX_ARGS) {
            strcpy(error, "SYNTAX");
            return ST_BAD_ARG;
        }
        *equal = '\0';
        const char *key = token;
        const char *value = equal + 1;
        if (strlen(key) >= ARG_KEY_MAX || strlen(value) >= ARG_VAL_MAX) {
            strcpy(error, "SYNTAX");
            return ST_BAD_ARG;
        }
        char normalized[ARG_KEY_MAX];
        strcpy(normalized, key);
        for (size_t i = 0; normalized[i] != '\0'; ++i) {
            normalized[i] = (char)tolower((unsigned char)normalized[i]);
        }
        for (int i = 0; i < out->argc; ++i) {
            if (strcmp(out->args[i].key, normalized) == 0) {
                strcpy(error, "SYNTAX");
                return ST_BAD_ARG;
            }
        }
        Arg *arg = &out->args[out->argc++];
        strcpy(arg->key, normalized);
        strcpy(arg->value, value);
    }
    return ST_OK;
}

const char *lex_arg(const Command *cmd, const char *key) {
    for (int i = 0; i < cmd->argc; ++i) {
        if (strcmp(cmd->args[i].key, key) == 0) {
            return cmd->args[i].value;
        }
    }
    return NULL;
}

bool lex_has_arg(const Command *cmd, const char *key) {
    return lex_arg(cmd, key) != NULL;
}

StatusCode lex_require_keys(const Command *cmd, const char *allowed[], int allowed_n,
                            const char *required[], int required_n, char error[8]) {
    for (int i = 0; i < cmd->argc; ++i) {
        bool known = false;
        for (int j = 0; j < allowed_n; ++j) {
            if (strcmp(cmd->args[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
    }
    for (int i = 0; i < required_n; ++i) {
        if (!lex_has_arg(cmd, required[i])) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
