#include "common.h"
#include <errno.h>

const char *st_name(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_EMPTY:
        return "EMPTY";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_UNKNOWN_CMD:
        return "UNKNOWN_CMD";
    case ST_DUP_ID:
        return "DUP_ID";
    case ST_NO_HUNTER:
        return "NO_HUNTER";
    case ST_NO_MONSTER:
        return "NO_MONSTER";
    case ST_TIER:
        return "TIER";
    case ST_COINS:
        return "COINS";
    case ST_NO_HISTORY:
        return "NO_HISTORY";
    }
    return "BAD_ARG";
}

const char *lex_arg(const Args *args, const char *key) {
    int index = 0;
    for (; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_line(char *line, char *command, size_t command_cap, Args *args) {
    char *token = strtok(line, " \t\r\n");
    if (token == NULL || token[0] == '#') {
        return ST_EMPTY;
    }
    size_t length = strlen(token);
    if (length >= command_cap) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isupper((unsigned char)token[index])) {
            return ST_UNKNOWN_CMD;
        }
    }
    strcpy(command, token);
    args->count = 0;
    int token_count = 1;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        token_count += 1;
        if (token_count > MAX_ARGS + 1) {
            return ST_BAD_ARG;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(equals - token);
        if (key_length == 0 || key_length >= MAX_KEY ||
            !isalpha((unsigned char)token[0])) {
            return ST_BAD_ARG;
        }
        for (size_t index = 0; index < key_length; ++index) {
            if (!isalnum((unsigned char)token[index]) && token[index] != '_') {
                return ST_BAD_ARG;
            }
        }
        if (strlen(equals + 1) >= MAX_VALUE) {
            return ST_BAD_ARG;
        }
        Arg *slot = &args->items[args->count];
        memcpy(slot->key, token, key_length);
        slot->key[key_length] = '\0';
        strcpy(slot->value, equals + 1);
        for (int prior = 0; prior < args->count; ++prior) {
            if (strcmp(args->items[prior].key, slot->key) == 0) {
                return ST_BAD_ARG;
            }
        }
        args->count += 1;
    }
    return ST_OK;
}

int64_t lex_parse_int(const char *value, int64_t low, int64_t high,
                      StatusCode *status) {
    if (value == NULL || value[0] == '\0') {
        *status = ST_BAD_ARG;
        return 0;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (start >= strlen(value)) {
        *status = ST_BAD_ARG;
        return 0;
    }
    for (size_t index = start; value[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)value[index])) {
            *status = ST_BAD_ARG;
            return 0;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(value, &end, 10);
    if (errno != 0 || end == value || *end != '\0' || parsed < low || parsed > high) {
        *status = ST_BAD_ARG;
        return 0;
    }
    *status = ST_OK;
    return (int64_t)parsed;
}

bool lex_id_valid(const char *value) {
    if (value == NULL) {
        return false;
    }
    size_t length = strlen(value);
    if (length < 1 || length >= MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)value[index]) && value[index] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_require_keys(const Args *args, const char **required, int required_count,
                      const char **optional, int optional_count, StatusCode *status) {
    for (int index = 0; index < required_count; ++index) {
        if (lex_arg(args, required[index]) == NULL) {
            *status = ST_BAD_ARG;
            return false;
        }
    }
    for (int index = 0; index < args->count; ++index) {
        bool allowed = false;
        for (int pick = 0; pick < required_count; ++pick) {
            allowed = allowed || strcmp(args->items[index].key, required[pick]) == 0;
        }
        for (int pick = 0; pick < optional_count; ++pick) {
            allowed = allowed || strcmp(args->items[index].key, optional[pick]) == 0;
        }
        if (!allowed) {
            *status = ST_BAD_ARG;
            return false;
        }
    }
    *status = ST_OK;
    return true;
}

const char *lex_literal(const char *value, const char **choices, int count,
                        StatusCode *status) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(value, choices[index]) == 0) {
            *status = ST_OK;
            return choices[index];
        }
    }
    *status = ST_BAD_ARG;
    return NULL;
}
