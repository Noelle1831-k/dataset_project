#include "common.h"

const char *lex_status_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOTFOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_DUP:
        return "DUP";
    case ST_CAPACITY:
        return "CAPACITY";
    case ST_STATE:
        return "STATE";
    case ST_UNKNOWN:
        return "UNKNOWN";
    default:
        return "ERROR";
    }
}

const char *lex_args_get(const Args *args, const char *key)
{
    int index;
    for (index = 0; index < args->count; index++) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool lex_args_has(const Args *args, const char *key)
{
    return lex_args_get(args, key) != NULL;
}

StatusCode lex_parse(const char *line, char *command, Args *args)
{
    char work[LINE_LEN];
    char *token;
    size_t length = strlen(line);
    int index;

    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    args->count = 0;
    command[0] = '\0';

    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= COMMAND_LEN) {
        return ST_SYNTAX;
    }
    strcpy(command, token);
    for (index = 0; command[index] != '\0'; index++) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }

    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *sep;
        Pair *pair;

        if (args->count >= MAX_PAIRS) {
            return ST_SYNTAX;
        }
        sep = strchr(token, '=');
        if (sep == NULL || strchr(sep + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *sep = '\0';
        if (token[0] == '\0' || sep[1] == '\0') {
            return ST_SYNTAX;
        }
        if (strlen(token) >= KEY_LEN || strlen(sep + 1) >= VALUE_LEN) {
            return ST_SYNTAX;
        }
        pair = &args->items[args->count];
        strcpy(pair->key, token);
        strcpy(pair->value, sep + 1);
        args->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_validate_keys(const Args *args, const char *const *allowed, int count)
{
    int index;
    int probe;
    for (index = 0; index < args->count; index++) {
        bool known = false;
        for (probe = 0; probe < count; probe++) {
            if (strcmp(args->items[index].key, allowed[probe]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
        for (probe = 0; probe < index; probe++) {
            if (strcmp(args->items[index].key, args->items[probe].key) == 0) {
                return ST_SYNTAX;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    int64_t value = 0;
    size_t index;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    for (index = 0; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(text[index] - '0');
        if (value > high) {
            return ST_BAD_ARG;
        }
    }
    if (value < low) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out)
{
    size_t index;
    size_t length;
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(text);
    if (length < 1 || length >= NAME_LEN) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; index++) {
        char ch = text[index];
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (index == 0) {
            if (!alpha) {
                return ST_BAD_ARG;
            }
        } else if (!(alpha || digit || ch == '_')) {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_decode_choice(const char *text, const char *const *choices, int count,
                             char *out)
{
    int index;
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < count; index++) {
        if (strcmp(text, choices[index]) == 0) {
            strcpy(out, text);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
