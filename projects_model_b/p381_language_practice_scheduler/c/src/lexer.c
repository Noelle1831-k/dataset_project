#include "common.h"

void err_set(Err *err, const char *code) {
    if (err == NULL) {
        return;
    }
    snprintf(err->code, ERR_LEN, "%s", code);
}

void err_print(const Err *err) {
    printf("ERR %s\n", err->code);
}

bool err_has(const Err *err) {
    return err->code[0] != '\0';
}

StatusCode lex_split(const char *line, TokenVec *out, Err *err) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= LEX_MAX_TOKENS) {
            err_set(err, "ARGS");
            return ST_BAD_ARG;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < LEX_TOKEN_LEN - 1) {
                out->tokens[out->count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        out->tokens[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_require_arity(const TokenVec *tv, int expected, Err *err) {
    if (tv->count != expected) {
        err_set(err, "ARGS");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static int scan_number(const char *text, uint64_t *magnitude, int *negative) {
    size_t index = 0;
    uint64_t acc = 0;
    int digits = 0;
    *negative = 0;
    if (text[0] == '+' || text[0] == '-') {
        *negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return 1;
    }
    for (; text[index] != '\0'; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!isdigit(ch)) {
            return 1;
        }
        unsigned digit = (unsigned)(ch - '0');
        if (acc > (UINT64_MAX - digit) / 10u) {
            return 2;
        }
        acc = acc * 10u + digit;
        digits++;
    }
    *magnitude = acc;
    return digits > 0 ? 0 : 1;
}

StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out, Err *err) {
    uint64_t magnitude = 0;
    int negative = 0;
    int rc = scan_number(token, &magnitude, &negative);
    if (rc == 1) {
        err_set(err, "BAD_INT");
        return ST_BAD_ARG;
    }
    if (rc == 2 || magnitude > (uint64_t)INT64_MAX) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    int64_t value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (value < low || value > high) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_ident(const char *token, char *out, size_t cap, Err *err) {
    size_t length = strlen(token);
    if (length < 2 || length > 12 || !islower((unsigned char)token[0])) {
        err_set(err, "BAD_TOKEN");
        return ST_BAD_ARG;
    }
    for (size_t index = 1; index < length; index++) {
        unsigned char ch = (unsigned char)token[index];
        if (!islower(ch) && !isdigit(ch) && ch != '_') {
            err_set(err, "BAD_TOKEN");
            return ST_BAD_ARG;
        }
    }
    if (length + 1 > cap) {
        err_set(err, "BAD_TOKEN");
        return ST_BAD_ARG;
    }
    memcpy(out, token, length + 1);
    return ST_OK;
}

StatusCode lex_skill(const char *token, char *out, size_t cap, Err *err) {
    int count = 0;
    const char *const *skills = dom_skills(&count);
    for (int index = 0; index < count; index++) {
        if (strcmp(skills[index], token) == 0) {
            if (strlen(token) + 1 > cap) {
                err_set(err, "BAD_SKILL");
                return ST_BAD_ARG;
            }
            memcpy(out, token, strlen(token) + 1);
            return ST_OK;
        }
    }
    err_set(err, "BAD_SKILL");
    return ST_BAD_ARG;
}

StatusCode lex_command(const char *token, char *out, size_t cap, Err *err) {
    size_t length = strlen(token);
    if (length == 0) {
        err_set(err, "BAD_CMD");
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isupper((unsigned char)token[index])) {
            err_set(err, "BAD_CMD");
            return ST_BAD_ARG;
        }
    }
    if (length + 1 > cap) {
        err_set(err, "BAD_CMD");
        return ST_BAD_ARG;
    }
    memcpy(out, token, length + 1);
    return ST_OK;
}
