#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_alpha_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

int split_tokens(const char *line, Tokens *tokens) {
    size_t i = 0;
    size_t length = strlen(line);
    tokens->count = 0;
    while (i < length && is_space_char(line[i])) {
        i += 1;
    }
    while (i < length) {
        size_t start = i;
        size_t span = 0;
        while (i < length && !is_space_char(line[i])) {
            i += 1;
        }
        if (tokens->count >= MAX_TOKENS) {
            tokens->count = MAX_TOKENS + 1;
            return tokens->count;
        }
        span = i - start;
        if (span >= TOKEN_LEN) {
            span = TOKEN_LEN - 1;
        }
        memcpy(tokens->items[tokens->count], line + start, span);
        tokens->items[tokens->count][span] = '\0';
        tokens->count += 1;
        while (i < length && is_space_char(line[i])) {
            i += 1;
        }
    }
    return tokens->count;
}

const char *parse_int_strict(const char *tok, int *value) {
    size_t start = 0;
    size_t len = 0;
    int total = 0;
    int negative = 0;
    if (tok == NULL || tok[0] == '\0') {
        return "ARG";
    }
    negative = tok[0] == '-';
    start = negative ? 1 : 0;
    len = strlen(tok) - start;
    if (len == 0 || len > 9) {
        return "ARG";
    }
    for (size_t i = start; tok[i] != '\0'; i += 1) {
        if (!is_digit_char(tok[i])) {
            return "ARG";
        }
        total = total * 10 + (tok[i] - '0');
    }
    if (negative) {
        total = -total;
    }
    *value = total;
    return NULL;
}

const char *parse_bounded(const char *tok, int low, int high, int *value) {
    int parsed = 0;
    const char *err = parse_int_strict(tok, &parsed);
    if (err != NULL) {
        return err;
    }
    if (parsed < low || parsed > high) {
        return "ARG";
    }
    *value = parsed;
    return NULL;
}

const char *parse_uint(const char *tok, int *value) {
    int parsed = 0;
    const char *err = parse_int_strict(tok, &parsed);
    if (err != NULL) {
        return err;
    }
    if (parsed < 0) {
        return "ARG";
    }
    *value = parsed;
    return NULL;
}

const char *parse_id(const char *tok, char *out) {
    size_t len = 0;
    if (tok == NULL || tok[0] == '\0') {
        return "ARG";
    }
    len = strlen(tok);
    if (len < 1 || len > 8) {
        return "ARG";
    }
    if (!is_alpha_char(tok[0])) {
        return "ARG";
    }
    for (size_t i = 1; i < len; i += 1) {
        char ch = tok[i];
        if (!is_alpha_char(ch) && !is_digit_char(ch) && ch != '_') {
            return "ARG";
        }
    }
    memcpy(out, tok, len);
    out[len] = '\0';
    return NULL;
}

const char *require_arity(const Tokens *tokens, int expected) {
    if (tokens->count != expected) {
        return "SYNTAX";
    }
    return NULL;
}

void append_text(char *buf, size_t cap, int *len, const char *text) {
    size_t used = (size_t)*len;
    size_t need = strlen(text);
    if (used >= cap) {
        return;
    }
    if (need > cap - used - 1) {
        need = cap - used - 1;
    }
    memcpy(buf + used, text, need);
    buf[used + need] = '\0';
    *len += (int)need;
}

void append_int(char *buf, size_t cap, int *len, int value) {
    char tmp[24];
    snprintf(tmp, sizeof(tmp), "%d", value);
    append_text(buf, cap, len, tmp);
}

int result_error(Result *res, const char *code) {
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "ERR %s", code);
    return 0;
}
