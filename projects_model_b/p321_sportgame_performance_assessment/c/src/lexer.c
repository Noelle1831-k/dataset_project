#include "common.h"

void lex_split(const char *line, Tokens *tokens)
{
    size_t position = 0;
    tokens->count = 0;
    while (line[position] != '\0') {
        while (line[position] != '\0' && isspace((unsigned char)line[position])) {
            position++;
        }
        if (line[position] == '\0') {
            break;
        }
        if (tokens->count >= LEX_MAX_TOKENS) {
            break;
        }
        size_t length = 0;
        while (line[position] != '\0' && !isspace((unsigned char)line[position])) {
            if (length < LEX_MAX_TOKEN - 1) {
                tokens->items[tokens->count][length] = line[position];
                length++;
            }
            position++;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count++;
    }
}

static bool lex_valid_key(const char *key)
{
    bool has_lower = false;
    if (key[0] == '\0') {
        return false;
    }
    for (size_t index = 0; key[index] != '\0'; index++) {
        if (key[index] >= 'A' && key[index] <= 'Z') {
            return false;
        }
        if (key[index] >= 'a' && key[index] <= 'z') {
            has_lower = true;
        }
    }
    return has_lower;
}

bool lex_parse_args(const Tokens *tokens, int start, Args *args)
{
    args->count = 0;
    args->valid = true;
    for (int index = start; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            args->valid = false;
            return false;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || value_length == 0 ||
            key_length >= LEX_MAX_KEY || value_length >= LEX_MAX_VALUE ||
            args->count >= LEX_MAX_ARGS) {
            args->valid = false;
            return false;
        }
        char key[LEX_MAX_KEY];
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        if (!lex_valid_key(key)) {
            args->valid = false;
            return false;
        }
        for (int prior = 0; prior < args->count; prior++) {
            if (strcmp(args->keys[prior], key) == 0) {
                args->valid = false;
                return false;
            }
        }
        strcpy(args->keys[args->count], key);
        strcpy(args->values[args->count], equals + 1);
        args->count++;
    }
    return true;
}

const char *lex_get(const Args *args, const char *key)
{
    for (int index = 0; index < args->count; index++) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

bool lex_int(const char *text, i64 *value)
{
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    size_t length = strlen(text);
    if (start == length || length - start > 9) {
        return false;
    }
    i64 parsed = 0;
    for (size_t index = start; index < length; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        parsed = parsed * 10 + (text[index] - '0');
    }
    *value = text[0] == '-' ? -parsed : parsed;
    return true;
}

bool lex_exact(const Args *args, const char *const *required, int count)
{
    if (!args->valid || args->count != count) {
        return false;
    }
    for (int index = 0; index < count; index++) {
        if (lex_get(args, required[index]) == NULL) {
            return false;
        }
    }
    return true;
}

void lex_command(const Tokens *tokens, char *output, size_t size)
{
    if (tokens->count == 0 || size == 0) {
        if (size > 0) {
            output[0] = '\0';
        }
        return;
    }
    size_t index = 0;
    while (tokens->items[0][index] != '\0' && index + 1 < size) {
        output[index] = (char)toupper((unsigned char)tokens->items[0][index]);
        index++;
    }
    output[index] = '\0';
}

const char *status_name(StatusCode status)
{
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_ARG: return "ARG";
    case ST_BOUNDS: return "BOUNDS";
    case ST_RANGE: return "RANGE";
    case ST_EMPTY: return "EMPTY";
    case ST_DUP_ID: return "DUP_ID";
    case ST_DUP_MATCH: return "DUP_MATCH";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_CMD: return "CMD";
    default: return "OK";
    }
}
