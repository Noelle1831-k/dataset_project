#include "app.h"

void copy_field(char *dst, const char *src, int size) {
    int n = (int)strlen(src);
    if (n >= size) {
        n = size - 1;
    }
    if (n < 0) {
        n = 0;
    }
    memcpy(dst, src, (size_t)n);
    dst[n] = '\0';
}

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
    int count = 0;
    int len = 0;
    char chunk[TOKEN_LEN];
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (is_space_char(ch)) {
            if (len > 0) {
                chunk[len] = '\0';
                if (count < MAX_TOKENS) {
                    copy_field(tokens[count], chunk, TOKEN_LEN);
                    count += 1;
                }
                len = 0;
            }
        } else {
            if (len < TOKEN_LEN - 1) {
                chunk[len] = ch;
                len += 1;
            }
        }
        i += 1;
    }
    if (len > 0) {
        chunk[len] = '\0';
        if (count < MAX_TOKENS) {
            copy_field(tokens[count], chunk, TOKEN_LEN);
            count += 1;
        }
    }
    return count;
}

int is_lower_ident(const char *text) {
    int n = (int)strlen(text);
    if (n == 0) {
        return 0;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return 0;
    }
    for (int i = 0; i < n; i += 1) {
        char ch = text[i];
        int okLower = ch >= 'a' && ch <= 'z';
        int okDigit = ch >= '0' && ch <= '9';
        int okExtra = ch == '_';
        if (!okLower && !okDigit && !okExtra) {
            return 0;
        }
    }
    return 1;
}

int is_command_word(const char *text) {
    int n = (int)strlen(text);
    if (n == 0) {
        return 0;
    }
    for (int i = 0; i < n; i += 1) {
        char ch = text[i];
        int okUpper = ch >= 'A' && ch <= 'Z';
        int okExtra = ch == '_';
        if (!okUpper && !okExtra) {
            return 0;
        }
    }
    return 1;
}

int parse_digits(const char *text, long long *out) {
    int n = (int)strlen(text);
    *out = 0;
    if (n == 0 || n > 12) {
        return 0;
    }
    long long value = 0;
    for (int i = 0; i < n; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    if (value > 1000000000000LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_ranged(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_digits(text, &value)) {
        *out = 0;
        return 0;
    }
    if (value < low || value > high) {
        *out = 0;
        return 0;
    }
    *out = value;
    return 1;
}

int token_count_is(int count, int wanted) {
    return count == wanted;
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
