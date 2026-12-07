#include "app.h"

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

void out_reset(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    out->count += 1;
}

int split_tokens(const char *line, Tokens *tokens) {
    size_t length = strlen(line);
    size_t pos = 0;
    tokens->count = 0;
    while (pos < length) {
        while (pos < length && is_space(line[pos])) {
            pos += 1;
        }
        if (pos >= length) {
            break;
        }
        size_t start = pos;
        while (pos < length && !is_space(line[pos])) {
            pos += 1;
        }
        size_t span = pos - start;
        if (span > MAX_TOKEN_LEN) {
            span = MAX_TOKEN_LEN;
        }
        if (tokens->count < MAX_TOKENS) {
            memcpy(tokens->items[tokens->count], line + start, span);
            tokens->items[tokens->count][span] = '\0';
            tokens->count += 1;
        }
    }
    return tokens->count;
}

void copy_args(const Tokens *tokens, Tokens *args) {
    args->count = 0;
    for (int i = 1; i < tokens->count; i += 1) {
        strcpy(args->items[args->count], tokens->items[i]);
        args->count += 1;
    }
}

void upper_command(const char *src, char *dst) {
    size_t i = 0;
    while (src[i] != '\0' && i < MAX_TOKEN_LEN) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

int parse_int_token(const char *tok, long long *value) {
    size_t length = strlen(tok);
    if (length == 0) {
        return 0;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    for (size_t i = start; i < length; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
    }
    long long total = 0;
    for (size_t i = start; i < length; i += 1) {
        total = total * 10 + (long long)(tok[i] - '0');
        if (total > 1000000000000LL) {
            total = 1000000000000LL;
        }
    }
    *value = sign * total;
    return 1;
}

int parse_range(const char *tok, int lo, int hi, int *value) {
    long long parsed = 0;
    if (!parse_int_token(tok, &parsed)) {
        return 0;
    }
    if (parsed < (long long)lo || parsed > (long long)hi) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int is_valid_id(const char *tok) {
    size_t length = strlen(tok);
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = tok[i];
        int alpha_num = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                        (ch >= '0' && ch <= '9');
        if (alpha_num) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}
