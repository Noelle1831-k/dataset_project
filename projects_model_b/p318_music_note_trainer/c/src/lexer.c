#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool lex_is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_is_id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (lex_is_digit(ch) || ch == '_' || ch == '-') {
        return true;
    }
    return false;
}

StatusCode lex_tokenize(const char *line, char tokens[][LEX_VAL_MAX], int max_tokens, int *count) {
    const char *cursor = line;
    int used = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_is_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (used >= max_tokens) {
            return ST_SYNTAX;
        }
        size_t length = 0;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            if (length + 1 < LEX_VAL_MAX) {
                tokens[used][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_split_kv(const char *raw, char *key, size_t key_cap, char *value, size_t value_cap) {
    const char *at = strchr(raw, '=');
    if (at == NULL || at == raw || at[1] == '\0') {
        return ST_SYNTAX;
    }
    size_t key_len = (size_t)(at - raw);
    if (key_len >= key_cap) {
        key_len = key_cap - 1;
    }
    size_t i = 0;
    for (; i < key_len; i++) {
        key[i] = (char)tolower((unsigned char)raw[i]);
    }
    key[i] = '\0';
    size_t value_len = strlen(at + 1);
    if (value_len >= value_cap) {
        value_len = value_cap - 1;
    }
    memcpy(value, at + 1, value_len);
    value[value_len] = '\0';
    return ST_OK;
}

StatusCode lex_parse_args(char tokens[][LEX_VAL_MAX], int count,
                          const char *const required[], int required_count, ArgList *out) {
    out->count = 0;
    for (int i = 0; i < count; i++) {
        char key[LEX_KEY_MAX];
        char value[LEX_VAL_MAX];
        if (lex_split_kv(tokens[i], key, sizeof(key), value, sizeof(value)) != ST_OK) {
            return ST_SYNTAX;
        }
        bool allowed = false;
        for (int r = 0; r < required_count; r++) {
            if (strcmp(key, required[r]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
        for (int k = 0; k < out->count; k++) {
            if (strcmp(key, out->key[k]) == 0) {
                return ST_SYNTAX;
            }
        }
        if (out->count >= ARG_SLOTS) {
            return ST_SYNTAX;
        }
        snprintf(out->key[out->count], LEX_KEY_MAX, "%s", key);
        snprintf(out->value[out->count], LEX_VAL_MAX, "%s", value);
        out->count++;
    }
    for (int r = 0; r < required_count; r++) {
        if (arg_get(out, required[r]) == NULL) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

const char *arg_get(const ArgList *args, const char *key) {
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->key[i], key) == 0) {
            return args->value[i];
        }
    }
    return NULL;
}

StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = raw;
    int64_t sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_BAD_ARG;
    }
    int64_t magnitude = 0;
    for (; *cursor != '\0'; cursor++) {
        if (!lex_is_digit(*cursor)) {
            return ST_BAD_ARG;
        }
        magnitude = magnitude * 10 + (int64_t)(*cursor - '0');
        if (magnitude > 1000000000000LL) {
            return ST_BAD_ARG;
        }
    }
    int64_t value = sign * magnitude;
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *raw, char *out, size_t cap) {
    size_t length = strlen(raw);
    if (length < 1 || length > 12 || length >= cap) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; i++) {
        if (!lex_is_id_char(raw[i])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}
