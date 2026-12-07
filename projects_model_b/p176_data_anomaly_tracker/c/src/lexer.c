#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}

int lex_tokenize(const char *line, Tokens *tokens) {
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        if (tokens->count >= MAX_TOKENS) return ST_BAD_ARG;
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_CAP - 1) return ST_BAD_ARG;
            tokens->tokens[tokens->count][length++] = *cursor++;
        }
        tokens->tokens[tokens->count][length] = '\0';
        ++tokens->count;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *token, i64 low, i64 high, i64 *out) {
    size_t index = 0;
    i64 sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') sign = -1;
        ++index;
    }
    if (token[index] == '\0') return ST_BAD_ARG;
    i64 value = 0;
    for (; token[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)token[index])) return ST_BAD_ARG;
        value = value * 10 + (token[index] - '0');
        if (value > 1000000000LL) return ST_BAD_ARG;
    }
    value *= sign;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

bool lex_valid_name(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length >= ID_CAP || !isalpha((unsigned char)token[0])) return false;
    for (size_t index = 1; index < length; ++index) {
        char ch = token[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

StatusCode lex_collect(const Tokens *tokens, Params *params) {
    params->count = 0;
    for (int index = 0; index < tokens->count; ++index) {
        const char *token = tokens->tokens[index];
        const char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(equal - token);
        size_t value_len = strlen(equal + 1);
        if (key_len == 0 || key_len >= sizeof(params->items[0].key) || value_len == 0 ||
            value_len >= sizeof(params->items[0].value) || params->count >= MAX_PARAMS) return ST_BAD_ARG;
        for (int prior = 0; prior < params->count; ++prior) {
            if (strncmp(params->items[prior].key, token, key_len) == 0 && params->items[prior].key[key_len] == '\0') {
                return ST_BAD_ARG;
            }
        }
        Param *slot = &params->items[params->count++];
        memcpy(slot->key, token, key_len);
        slot->key[key_len] = '\0';
        memcpy(slot->value, equal + 1, value_len + 1);
    }
    return ST_OK;
}

const char *lex_param(const Params *params, const char *key) {
    for (int index = 0; index < params->count; ++index) {
        if (strcmp(params->items[index].key, key) == 0) return params->items[index].value;
    }
    return NULL;
}

void out_push(Output *output, const char *line) {
    if (output->count >= MAX_LINES) return;
    snprintf(output->lines[output->count], LINE_CAP, "%s", line);
    ++output->count;
}
