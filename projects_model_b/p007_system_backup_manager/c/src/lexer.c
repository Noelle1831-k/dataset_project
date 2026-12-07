#include "common.h"

static int lex_is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static int lex_is_digit(char c) {
    return c >= '0' && c <= '9';
}

static int lex_is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static char lex_upper(char c) {
    if (c >= 'a' && c <= 'z') {
        return (char)(c - 'a' + 'A');
    }
    return c;
}

int lex_tokenize(char *line, Token *token) {
    char *cursor = line;
    token->raw_count = 0;
    while (lex_is_space(*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        token->verb[0] = '\0';
        return 0;
    }
    size_t length = 0;
    while (*cursor != '\0' && !lex_is_space(*cursor)) {
        if (length + 1 < sizeof(token->verb)) {
            token->verb[length] = lex_upper(*cursor);
            length++;
        }
        cursor++;
    }
    token->verb[length] = '\0';
    while (*cursor != '\0') {
        while (lex_is_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (token->raw_count < LEX_MAX_RAW) {
            token->raw[token->raw_count] = cursor;
            token->raw_count++;
        }
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return 1;
}

int lex_valid_id(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > LEX_ID_MAX) {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        char c = value[i];
        if (!lex_is_digit(c) && !lex_is_letter(c) && c != '_' && c != '-') {
            return 0;
        }
    }
    return 1;
}

int lex_valid_target(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > LEX_TARGET_MAX) {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        char c = value[i];
        if (!lex_is_digit(c) && !lex_is_letter(c) && c != '_' && c != '-' &&
            c != '.' && c != '/') {
            return 0;
        }
    }
    return 1;
}

StatusCode lex_decode_int(const char *text, int64_t *out, char err[LEX_ERR_MAX]) {
    size_t start = 0;
    int negative = 0;
    size_t length = strlen(text);
    if (length > 0 && (text[0] == '+' || text[0] == '-')) {
        negative = text[0] == '-';
        start = 1;
    }
    size_t digits = length - start;
    if (digits < 1 || digits > 9) {
        snprintf(err, LEX_ERR_MAX, "BAD_INT");
        return ST_BAD_ARG;
    }
    int64_t number = 0;
    for (size_t i = start; i < length; i++) {
        if (!lex_is_digit(text[i])) {
            snprintf(err, LEX_ERR_MAX, "BAD_INT");
            return ST_BAD_ARG;
        }
        number = number * 10 + (text[i] - '0');
    }
    *out = negative ? -number : number;
    return ST_OK;
}

StatusCode lex_decode_bounded(const char *text, int64_t low, int64_t high,
                              int64_t *out, char err[LEX_ERR_MAX]) {
    if (lex_decode_int(text, out, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (*out < low || *out > high) {
        snprintf(err, LEX_ERR_MAX, "RANGE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_split_args(const Token *token, ArgList *args, char err[LEX_ERR_MAX]) {
    args->count = 0;
    for (int i = 0; i < token->raw_count; i++) {
        char *item = token->raw[i];
        char *eq = strchr(item, '=');
        if (eq == NULL || eq == item || eq[1] == '\0') {
            snprintf(err, LEX_ERR_MAX, "SYNTAX");
            return ST_BAD_ARG;
        }
        for (char *p = item; p < eq; p++) {
            if (*p < 'a' || *p > 'z') {
                snprintf(err, LEX_ERR_MAX, "SYNTAX");
                return ST_BAD_ARG;
            }
        }
        if (args->count >= LEX_MAX_ARGS) {
            snprintf(err, LEX_ERR_MAX, "SYNTAX");
            return ST_BAD_ARG;
        }
        const char *key = item;
        char *value = eq + 1;
        *eq = '\0';
        for (int j = 0; j < args->count; j++) {
            if (strcmp(args->pairs[j].key, key) == 0) {
                snprintf(err, LEX_ERR_MAX, "DUP_ARG");
                return ST_BAD_ARG;
            }
        }
        args->pairs[args->count].key = key;
        args->pairs[args->count].value = value;
        args->count++;
    }
    return ST_OK;
}

StatusCode lex_check_keys(const ArgList *args, const char *const *allowed,
                          int allowed_count, char err[LEX_ERR_MAX]) {
    for (int i = 0; i < args->count; i++) {
        bool known = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(args->pairs[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            snprintf(err, LEX_ERR_MAX, "UNKNOWN_ARG");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

int lex_has(const ArgList *args, const char *key) {
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->pairs[i].key, key) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *lex_value(const ArgList *args, const char *key) {
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->pairs[i].key, key) == 0) {
            return args->pairs[i].value;
        }
    }
    return NULL;
}

const char *lex_require(const ArgList *args, const char *key, char err[LEX_ERR_MAX]) {
    const char *value = lex_value(args, key);
    if (value == NULL) {
        snprintf(err, LEX_ERR_MAX, "MISSING_ARG");
    }
    return value;
}
