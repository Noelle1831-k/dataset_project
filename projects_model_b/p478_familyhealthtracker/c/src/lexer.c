#include "common.h"

bool lex_tokenize(const char *line, LexTokens *tokens)
{
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count >= TOKEN_COUNT) {
            return false;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length == 0 || length >= TOKEN_CAP) {
            return false;
        }
        memcpy(tokens->items[tokens->count].text, start, length);
        tokens->items[tokens->count].text[length] = '\0';
        tokens->count++;
    }
    return true;
}

bool lex_decode(const LexTokens *tokens, ArgList *args)
{
    args->count = 0;
    for (int i = 0; i < tokens->count; i++) {
        if (args->count >= ARG_COUNT) {
            return false;
        }
        const char *token = tokens->items[i].text;
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return false;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= ARG_KEY_CAP || value_length >= ARG_VALUE_CAP) {
            return false;
        }
        memcpy(args->keys[args->count], token, key_length);
        args->keys[args->count][key_length] = '\0';
        strcpy(args->values[args->count], equals + 1);
        for (int j = 0; j < args->count; j++) {
            if (strcmp(args->keys[j], args->keys[args->count]) == 0) {
                return false;
            }
        }
        args->count++;
    }
    return true;
}

const char *lex_get(const ArgList *args, const char *key)
{
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->keys[i], key) == 0) {
            return args->values[i];
        }
    }
    return NULL;
}

bool lex_has(const ArgList *args, const char *key)
{
    return lex_get(args, key) != NULL;
}

bool lex_exact(const ArgList *args, const char *const *required,
               const char *const *optional)
{
    for (int i = 0; required[i] != NULL; i++) {
        if (!lex_has(args, required[i])) {
            return false;
        }
    }
    for (int i = 0; i < args->count; i++) {
        bool allowed = false;
        for (int j = 0; required[j] != NULL; j++) {
            if (strcmp(args->keys[i], required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; optional != NULL && optional[j] != NULL; j++) {
            if (strcmp(args->keys[i], optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int low, int high, int *value)
{
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[index] == '\0') {
        return false;
    }
    long long magnitude = 0;
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
        magnitude = magnitude * 10 + (text[index] - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
    }
    long long signed_value = (text[0] == '-') ? -magnitude : magnitude;
    if (signed_value < low || signed_value > high) {
        return false;
    }
    *value = (int)signed_value;
    return true;
}

bool lex_parse_decimal10(const char *text, int low, int high, int64_t *value)
{
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    bool negative = false;
    int index = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long whole = 0;
    int digits = 0;
    while (text[index] != '\0' && text[index] != '.') {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
        whole = whole * 10 + (text[index] - '0');
        if (whole > 100000000LL) {
            return false;
        }
        index++;
        digits++;
    }
    if (digits == 0) {
        return false;
    }
    int fraction = 0;
    if (text[index] == '.') {
        index++;
        if (!isdigit((unsigned char)text[index]) || text[index + 1] != '\0') {
            return false;
        }
        fraction = text[index] - '0';
    }
    int64_t tenths = whole * 10 + fraction;
    if (negative) {
        tenths = -tenths;
    }
    if (tenths < low || tenths > high) {
        return false;
    }
    *value = tenths;
    return true;
}

bool lex_valid_id(const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!(islower((unsigned char)ch) || isdigit((unsigned char)ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool lex_valid_name(const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}
