#include "app.h"

static bool is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return false;
}

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int len = 0;
    char cur[TOKEN_LEN];
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (is_space(ch)) {
            if (len > 0) {
                cur[len] = '\0';
                if (count < max_tokens) {
                    strcpy(tokens[count], cur);
                }
                count += 1;
                len = 0;
            }
        } else if (len < TOKEN_LEN - 1) {
            cur[len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0) {
        cur[len] = '\0';
        if (count < max_tokens) {
            strcpy(tokens[count], cur);
        }
        count += 1;
    }
    if (count > max_tokens) {
        return max_tokens;
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t start = 0;
    bool neg = false;
    if (tok[0] == '-' || tok[0] == '+') {
        neg = tok[0] == '-';
        start = 1;
    }
    if (start >= len) {
        return false;
    }
    long long val = 0;
    size_t i = start;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (long long)(ch - '0');
        if (val > 1000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = neg ? (int)(-val) : (int)val;
    return true;
}

bool parse_id(const char *tok, char *out) {
    size_t len = strlen(tok);
    if (len == 0 || len > 32) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        if (is_space(tok[i])) {
            return false;
        }
        i += 1;
    }
    strcpy(out, tok);
    return true;
}

void to_upper(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            text[i] = (char)(ch - 32);
        }
        i += 1;
    }
}
