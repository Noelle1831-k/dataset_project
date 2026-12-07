#include "common.h"

void out_init(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *format, ...) {
    if (out->count >= LTR_MAX_OUTPUT) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], LTR_LINE, format, args);
    va_end(args);
    out->count += 1;
}

void out_error(Output *out, const char *code) {
    out_add(out, "ERR %s", code);
}

bool lex_split(const char *line, TokenList *tokens) {
    tokens->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count >= LTR_MAX_TOKENS) {
            return false;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= LTR_MAX_TOKEN - 1) {
                return false;
            }
            tokens->items[tokens->count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return true;
}

bool lex_is_id(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > LTR_MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = value[index];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_is_name(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > LTR_MAX_NAME) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = value[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_to_i64(const char *value, int64_t low, int64_t high, int64_t *out) {
    if (value == NULL || *value == '\0') {
        return false;
    }
    size_t index = value[0] == '-' ? 1 : 0;
    if (value[index] == '\0') {
        return false;
    }
    int64_t number = 0;
    for (; value[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)value[index])) {
            return false;
        }
        int digit = value[index] - '0';
        if (number > (INT64_MAX - digit) / 10) {
            return false;
        }
        number = number * 10 + digit;
    }
    if (value[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    *out = number;
    return true;
}

bool lex_key_value(const char *token, char *key, char *value) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0') {
        return false;
    }
    size_t key_length = (size_t)(equals - token);
    if (key_length >= 32) {
        return false;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    size_t value_length = strlen(equals + 1);
    if (value_length >= 40) {
        return false;
    }
    memcpy(value, equals + 1, value_length + 1);
    return true;
}

bool lex_options(const TokenList *tokens, int start, Options *options) {
    options->count = 0;
    for (int index = start; index < tokens->count; ++index) {
        if (options->count >= LTR_MAX_OPTIONS) {
            return false;
        }
        Option *option = &options->items[options->count];
        if (!lex_key_value(tokens->items[index], option->key, option->value)) {
            return false;
        }
        for (int prior = 0; prior < options->count; ++prior) {
            if (strcmp(options->items[prior].key, option->key) == 0) {
                return false;
            }
        }
        options->count += 1;
    }
    return true;
}
