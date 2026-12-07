#include "common.h"

static const Arg *lex_arg(const ParsedCommand *command, const char *key) {
    int index = 0;
    while (index < command->arg_count) {
        if (strcmp(command->args[index].key, key) == 0) {
            return &command->args[index];
        }
        index += 1;
    }
    return NULL;
}

static bool lex_known(const char *const *keys, int count, const char *key) {
    int index = 0;
    while (index < count) {
        if (strcmp(keys[index], key) == 0) {
            return true;
        }
        index += 1;
    }
    return false;
}

StatusCode lex_parse(const char *line, ParsedCommand *command) {
    char work[MAX_LINE];
    char *token;
    snprintf(work, sizeof(work), "%s", line);
    memset(command, 0, sizeof(*command));
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_SYNTAX;
    }
    if (strlen(token) >= MAX_CMD_NAME) {
        return ST_SYNTAX;
    }
    snprintf(command->name, sizeof(command->name), "%s", token);
    for (size_t index = 0; index < strlen(command->name); index += 1) {
        command->name[index] = (char)toupper((unsigned char)command->name[index]);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (*token == '\0' || *(equals + 1) == '\0') {
            return ST_BAD_ARG;
        }
        if (command->arg_count >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        if (strlen(token) >= MAX_ARG_KEY || strlen(equals + 1) >= MAX_ARG_VALUE) {
            return ST_BAD_ARG;
        }
        Arg *arg = &command->args[command->arg_count];
        snprintf(arg->key, sizeof(arg->key), "%s", token);
        for (size_t index = 0; index < strlen(arg->key); index += 1) {
            arg->key[index] = (char)tolower((unsigned char)arg->key[index]);
        }
        snprintf(arg->value, sizeof(arg->value), "%s", equals + 1);
        if (lex_arg(command, arg->key) != NULL) {
            return ST_BAD_ARG;
        }
        command->arg_count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_decode_int(const ParsedCommand *command, const char *key, int64_t low, int64_t high, int64_t *value) {
    const Arg *arg = lex_arg(command, key);
    if (arg == NULL || arg->value[0] == '\0') {
        return ST_BAD_ARG;
    }
    const char *cursor = arg->value;
    bool negative = false;
    int64_t result = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_BAD_ARG;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        if (result > INT64_C(1000000000000)) {
            return ST_BAD_ARG;
        }
        result = result * 10 + (*cursor - '0');
        cursor += 1;
    }
    if (negative) {
        result = -result;
    }
    if (result < low || result > high) {
        return ST_BAD_ARG;
    }
    *value = result;
    return ST_OK;
}

StatusCode lex_decode_optional_int(const ParsedCommand *command, const char *key, int64_t fallback, int64_t low, int64_t high, int64_t *value) {
    if (lex_arg(command, key) == NULL) {
        *value = fallback;
        return ST_OK;
    }
    return lex_decode_int(command, key, low, high, value);
}

int lex_validate(const ParsedCommand *command, const char *const *required, int required_count, const char *const *optional, int optional_count) {
    int index = 0;
    while (index < required_count) {
        if (lex_arg(command, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
        index += 1;
    }
    index = 0;
    while (index < command->arg_count) {
        const char *key = command->args[index].key;
        if (!lex_known(required, required_count, key) && !lex_known(optional, optional_count, key)) {
            return ST_BAD_ARG;
        }
        index += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_choice(const ParsedCommand *command, const char *key, const char *const *choices, int choice_count, const char *fallback, const char **value) {
    const Arg *arg = lex_arg(command, key);
    const char *raw = fallback;
    char lower[MAX_ARG_VALUE];
    if (arg != NULL) {
        raw = arg->value;
    }
    snprintf(lower, sizeof(lower), "%s", raw);
    for (size_t index = 0; index < strlen(lower); index += 1) {
        lower[index] = (char)tolower((unsigned char)lower[index]);
    }
    int index = 0;
    while (index < choice_count) {
        if (strcmp(choices[index], lower) == 0) {
            *value = choices[index];
            return ST_OK;
        }
        index += 1;
    }
    return ST_BAD_ARG;
}
