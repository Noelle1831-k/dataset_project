#include "common.h"

static bool lex_is_alnum(char character) {
    return (character >= 'a' && character <= 'z') ||
           (character >= 'A' && character <= 'Z') ||
           (character >= '0' && character <= '9');
}

static bool lex_is_digits(const char *raw) {
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
    }
    return true;
}

void lex_trim(char *text) {
    size_t start = 0;
    while (text[start] != '\0' && isspace((unsigned char)text[start])) {
        ++start;
    }
    size_t length = strlen(text + start);
    while (length > 0 && isspace((unsigned char)text[start + length - 1])) {
        --length;
    }
    memmove(text, text + start, length);
    text[length] = '\0';
}

StatusCode lex_tokenize(const char *line, TokenList *tokens) {
    tokens->count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            ++index;
        }
        size_t length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length >= TH_TOKEN_LEN - 1) {
                return ST_SYNTAX;
            }
            tokens->items[tokens->count][length++] = line[index++];
        }
        if (length > 0) {
            if (tokens->count >= TH_MAX_TOKENS) {
                return ST_SYNTAX;
            }
            tokens->items[tokens->count][length] = '\0';
            tokens->count += 1;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_args(const TokenList *tokens, int start, Args *args) {
    args->count = 0;
    for (int index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if (equals == token) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= TH_KEY_LEN || value_length >= TH_VALUE_LEN) {
            return ST_BAD_ARG;
        }
        for (int existing = 0; existing < args->count; ++existing) {
            if (strncmp(args->keys[existing], token, key_length) == 0 &&
                args->keys[existing][key_length] == '\0') {
                return ST_BAD_ARG;
            }
        }
        if (args->count >= TH_MAX_ARGS) {
            return ST_BAD_ARG;
        }
        memcpy(args->keys[args->count], token, key_length);
        args->keys[args->count][key_length] = '\0';
        memcpy(args->values[args->count], equals + 1, value_length + 1);
        args->count += 1;
    }
    return ST_OK;
}

const char *arg_get(const Args *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

const char *arg_require(const Args *args, const char *key) {
    return arg_get(args, key);
}

StatusCode arg_ensure_known(const Args *args, const char *const *allowed) {
    for (int index = 0; index < args->count; ++index) {
        bool known = false;
        for (int item = 0; allowed[item] != NULL; ++item) {
            if (strcmp(args->keys[index], allowed[item]) == 0) {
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

StatusCode lex_decode_int(const char *raw, int64_t *value) {
    if (!lex_is_digits(raw)) {
        return ST_BAD_ARG;
    }
    int64_t result = 0;
    for (size_t index = 0; raw[index] != '\0'; ++index) {
        int digit = (int)(raw[index] - '0');
        if (result > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        result = result * 10 + digit;
        if (result > 1000000000000LL) {
            return ST_BAD_ARG;
        }
    }
    *value = result;
    return ST_OK;
}

StatusCode lex_bounded(int64_t value, int64_t low, int64_t high, int64_t *out) {
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_store_id(const char *raw, char out[25]) {
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 24) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!lex_is_alnum(raw[index]) && raw[index] != '_' && raw[index] != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_store_text(const char *raw, char out[33]) {
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 32) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        bool extra = raw[index] == '-' || raw[index] == '_' || raw[index] == '.' ||
                     raw[index] == ':' || raw[index] == '/' || raw[index] == '@';
        if (!lex_is_alnum(raw[index]) && !extra) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}
