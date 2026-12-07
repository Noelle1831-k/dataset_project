#include "app.h"
#include <ctype.h>

void copy_str(char *dst, const char *src, size_t cap) {
    if (cap == 0) {
        return;
    }
    snprintf(dst, cap, "%s", src);
}

bool is_alpha_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_ident(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > MAX_IDENT) {
        return false;
    }
    if (!(is_alpha_char(token[0]) || token[0] == '_')) {
        return false;
    }
    size_t index = 1;
    while (index < length) {
        char ch = token[index];
        if (!(is_alpha_char(ch) || is_digit_char(ch) || ch == '_')) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_integer(const char *token, int *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    int digits = 0;
    size_t index = start;
    while (index < length) {
        if (!is_digit_char(token[index])) {
            return false;
        }
        digits += 1;
        index += 1;
    }
    if (digits == 0 || digits > 11) {
        return false;
    }
    long long value = 0;
    index = start;
    while (index < length) {
        value = value * 10 + (long long)(token[index] - '0');
        index += 1;
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_uint(const char *token, int *out) {
    int value = 0;
    if (!parse_integer(token, &value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    *out = value;
    return true;
}

void tokenize_line(const char *line, Tokens *tokens) {
    tokens->count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            tokens->count = MAX_TOKENS + 1;
            return;
        }
        int slot = tokens->count;
        size_t used = 0;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            if (used + 1 < TOKEN_LEN) {
                tokens->words[slot][used] = line[index];
                used += 1;
            }
            index += 1;
        }
        tokens->words[slot][used] = '\0';
        tokens->count += 1;
    }
}

void command_of(const Tokens *tokens, char *out, size_t cap) {
    if (tokens->count <= 0 || cap == 0) {
        if (cap > 0) {
            out[0] = '\0';
        }
        return;
    }
    snprintf(out, cap, "%s", tokens->words[0]);
    size_t index = 0;
    while (out[index] != '\0') {
        char ch = out[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 'a' + 'A');
        }
        index += 1;
    }
}
