#include "common.h"

static bool lex_is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int lex_split(const char *line, Token *tokens, int max_tokens)
{
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_is_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            cursor++;
        }
        if (count >= max_tokens) {
            break;
        }
        Token *token = &tokens[count];
        size_t length = (size_t)(cursor - start);
        if (length >= sizeof(token->raw)) {
            length = sizeof(token->raw) - 1;
        }
        memcpy(token->raw, start, length);
        token->raw[length] = '\0';
        char *eq = strchr(token->raw, '=');
        if (eq != NULL) {
            *eq = '\0';
            snprintf(token->key, sizeof(token->key), "%s", token->raw);
            snprintf(token->value, sizeof(token->value), "%s", eq + 1);
            token->has_value = true;
        } else {
            snprintf(token->key, sizeof(token->key), "%s", token->raw);
            token->value[0] = '\0';
            token->has_value = false;
        }
        count++;
    }
    return count;
}

static void lex_param_set(ParamMap *params, const char *key, const char *value)
{
    char lower[48];
    lex_lower(lower, sizeof(lower), key);
    for (int index = 0; index < params->count; index++) {
        if (strcmp(params->items[index].key, lower) == 0) {
            snprintf(params->items[index].value,
                     sizeof(params->items[index].value), "%s", value);
            return;
        }
    }
    if (params->count >= MAX_PARAMS) {
        return;
    }
    Param *slot = &params->items[params->count];
    snprintf(slot->key, sizeof(slot->key), "%s", lower);
    snprintf(slot->value, sizeof(slot->value), "%s", value);
    params->count++;
}

void lex_args(const Token *tokens, int count, char *command, size_t cmd_cap,
              ParamMap *params)
{
    params->count = 0;
    command[0] = '\0';
    for (int index = 0; index < count; index++) {
        const Token *token = &tokens[index];
        if (token->has_value) {
            lex_param_set(params, token->key, token->value);
        } else if (command[0] == '\0') {
            lex_upper(command, cmd_cap, token->raw);
        }
    }
}

const char *lex_param(const ParamMap *params, const char *name)
{
    for (int index = 0; index < params->count; index++) {
        if (strcmp(params->items[index].key, name) == 0) {
            return params->items[index].value;
        }
    }
    return NULL;
}

bool lex_i64(const char *text, int64_t *out)
{
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        int digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return true;
}

int64_t lex_idiv(int64_t a, int64_t b)
{
    if (b == 0) {
        return 0;
    }
    return a / b;
}

int64_t lex_clamp(int64_t value, int64_t low, int64_t high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

void lex_upper(char *dst, size_t cap, const char *src)
{
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    for (; src[index] != '\0' && index + 1 < cap; index++) {
        char ch = src[index];
        dst[index] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
    }
    dst[index] = '\0';
}

void lex_lower(char *dst, size_t cap, const char *src)
{
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    for (; src[index] != '\0' && index + 1 < cap; index++) {
        char ch = src[index];
        dst[index] = (ch >= 'A' && ch <= 'Z') ? (char)(ch - 'A' + 'a') : ch;
    }
    dst[index] = '\0';
}
