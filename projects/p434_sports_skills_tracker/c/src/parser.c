#include "app.h"

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_alpha_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char tokens[][TOKEN_BUF], int max_tokens) {
    char current[TOKEN_BUF];
    int count = 0;
    int len = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                current[len] = '\0';
                if (count < max_tokens) {
                    strcpy(tokens[count], current);
                }
                count += 1;
                len = 0;
            }
        } else if (len < TOKEN_BUF - 1) {
            current[len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0) {
        current[len] = '\0';
        if (count < max_tokens) {
            strcpy(tokens[count], current);
        }
        count += 1;
    }
    if (count > max_tokens) {
        count = max_tokens;
    }
    return count;
}

int parse_int(const char *token, long long *out) {
    int idx = 0;
    int negative = 0;
    long long value = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-') {
        negative = 1;
        idx = 1;
    }
    if (token[idx] == '\0') {
        return 0;
    }
    while (token[idx] != '\0') {
        char ch = token[idx];
        if (!is_digit_char(ch)) {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
        idx += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int is_ident(const char *token, int max_len) {
    int len = 0;
    int i = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    while (token[len] != '\0') {
        len += 1;
    }
    if (len > max_len) {
        return 0;
    }
    while (token[i] != '\0') {
        char ch = token[i];
        if (is_digit_char(ch) || is_alpha_char(ch) || ch == '_') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}
