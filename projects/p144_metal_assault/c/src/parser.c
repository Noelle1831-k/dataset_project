#include "app.h"

#include <stdarg.h>

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void tokenize(const char *line, Tokens *tokens) {
    int i = 0;
    tokens->count = 0;
    while (line[i] != '\0' && tokens->count < MAX_TOKENS) {
        while (is_space(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !is_space(line[i])) {
            if (len < MAX_TOKEN_LEN - 1) {
                tokens->items[tokens->count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        tokens->items[tokens->count][len] = '\0';
        tokens->count += 1;
    }
}

void cmd_name(const Tokens *tokens, char *out, int cap) {
    if (tokens->count == 0 || cap <= 1) {
        if (cap > 0) {
            out[0] = '\0';
        }
        return;
    }
    int i = 0;
    const char *src = tokens->items[0];
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    int value = 0;
    int digits = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        if (digits > 9) {
            return false;
        }
        i += 1;
    }
    *out = sign * value;
    return true;
}

bool arg_int(const Tokens *tokens, int idx, int *out) {
    if (idx < 0 || idx >= tokens->count) {
        return false;
    }
    return parse_int(tokens->items[idx], out);
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool has_args(const Tokens *tokens, int count) {
    return tokens->count - 1 == count;
}

char *make_msg(const char *fmt, ...) {
    char buffer[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    size_t len = strlen(buffer);
    char *text = (char *)malloc(len + 1);
    if (text == NULL) {
        return NULL;
    }
    memcpy(text, buffer, len + 1);
    return text;
}

char *err_msg(const char *code) {
    return make_msg("ERR %s", code);
}

char *str_append(char *base, const char *extra) {
    size_t a = strlen(base);
    size_t b = strlen(extra);
    char *merged = (char *)malloc(a + b + 1);
    if (merged == NULL) {
        free(base);
        return NULL;
    }
    memcpy(merged, base, a);
    memcpy(merged + a, extra, b + 1);
    free(base);
    return merged;
}
