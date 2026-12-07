#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static void lex_copy(char *dest, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dest, src, len);
    dest[len] = '\0';
}

StatusCode lex_tokenize(const char *line, Args *args) {
    const char *cursor = line;
    char token[KEY_CAP + VALUE_CAP];
    size_t len;
    int idx;
    args->count = 0;
    while (*cursor != '\0' && lex_is_space(*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_BAD_SYNTAX;
    }
    len = 0;
    while (*cursor != '\0' && !lex_is_space(*cursor)) {
        if (*cursor == '=' || *cursor < 'A' || *cursor > 'Z' || len + 1 >= CMD_CAP) {
            return ST_BAD_SYNTAX;
        }
        args->command[len++] = *cursor++;
    }
    args->command[len] = '\0';
    while (true) {
        const char *equals;
        size_t key_len;
        size_t value_len;
        Arg *arg;
        while (*cursor != '\0' && lex_is_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        len = 0;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            if (len + 1 >= sizeof(token)) {
                return ST_BAD_SYNTAX;
            }
            token[len++] = *cursor++;
        }
        token[len] = '\0';
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_BAD_SYNTAX;
        }
        key_len = (size_t)(equals - token);
        value_len = strlen(equals + 1);
        if (key_len + 1 > KEY_CAP || value_len + 1 > VALUE_CAP || args->count >= ARG_CAP) {
            return ST_BAD_SYNTAX;
        }
        arg = &args->args[args->count];
        memcpy(arg->key, token, key_len);
        arg->key[key_len] = '\0';
        memcpy(arg->value, equals + 1, value_len + 1);
        for (idx = 0; idx < args->count; idx++) {
            if (strcmp(args->args[idx].key, arg->key) == 0) {
                return ST_BAD_SYNTAX;
            }
        }
        args->count++;
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t len = strlen(text);
    size_t idx;
    int64_t value = 0;
    if (len == 0) {
        return ST_BAD_ARG;
    }
    for (idx = 0; idx < len; idx++) {
        if (!isdigit((unsigned char)text[idx])) {
            return ST_BAD_ARG;
        }
    }
    if (len > 12) {
        return ST_RANGE;
    }
    for (idx = 0; idx < len; idx++) {
        value = value * 10 + (text[idx] - '0');
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out, size_t cap) {
    size_t len = strlen(text);
    size_t idx;
    if (len == 0 || len > 24) {
        return ST_BAD_ARG;
    }
    for (idx = 0; idx < len; idx++) {
        const char ch = text[idx];
        const bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '.' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    lex_copy(out, cap, text);
    return ST_OK;
}

StatusCode lex_decode_choice(const char *text, const char *const *allowed, int allowed_count,
                             char *out, size_t cap) {
    int idx;
    for (idx = 0; idx < allowed_count; idx++) {
        if (strcmp(allowed[idx], text) == 0) {
            lex_copy(out, cap, text);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_check_keys(const Args *args, const char *const *allowed, int allowed_count) {
    int pos;
    int idx;
    for (pos = 0; pos < args->count; pos++) {
        bool found = false;
        for (idx = 0; idx < allowed_count; idx++) {
            if (strcmp(args->args[pos].key, allowed[idx]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_fetch(const Args *args, const char *key) {
    int idx;
    for (idx = 0; idx < args->count; idx++) {
        if (strcmp(args->args[idx].key, key) == 0) {
            return args->args[idx].value;
        }
    }
    return NULL;
}

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_SYNTAX: return "BAD_SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_DUP_ID: return "DUP_ID";
        case ST_DUP_SHOT: return "DUP_SHOT";
        case ST_NO_ATHLETE: return "NO_ATHLETE";
        case ST_NO_SHOT: return "NO_SHOT";
        case ST_RANGE: return "RANGE";
        case ST_ROLLBACK_EMPTY: return "ROLLBACK_EMPTY";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
    }
    return "BAD_ARG";
}
