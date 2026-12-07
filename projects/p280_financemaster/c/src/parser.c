#include "app.h"

#include <ctype.h>

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

int split_tokens(const char *line, Tokens *tokens) {
    tokens->count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && !is_space_char(line[index])) {
            index += 1;
        }
        size_t span = index - start;
        if (tokens->count >= MAX_TOKENS || span >= MAX_TOKEN_LEN) {
            return 0;
        }
        memcpy(tokens->tokens[tokens->count], line + start, span);
        tokens->tokens[tokens->count][span] = '\0';
        tokens->count += 1;
    }
    return 1;
}

int parse_ll(const char *text, ll *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    ll sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    ll value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ll)(ch - '0');
        if (value > MAX_INT) {
            return 0;
        }
        index += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_nonneg(const char *text, ll *out) {
    ll value = 0;
    if (!parse_ll(text, &value)) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    *out = value;
    return 1;
}

void upper_copy(char *dst, const char *src, size_t cap) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = (char)toupper((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}

void lines_reset(Lines *out) {
    out->count = 0;
}

void lines_push(Lines *out, const char *text) {
    if (out->count >= MAX_LINES) {
        return;
    }
    snprintf(out->lines[out->count], LINE_LEN, "%s", text);
    out->count += 1;
}

int lines_is_error(const Lines *out) {
    if (out->count <= 0) {
        return 1;
    }
    return strncmp(out->lines[0], "ERR", 3) == 0;
}
