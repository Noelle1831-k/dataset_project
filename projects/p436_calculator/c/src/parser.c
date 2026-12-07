#include "app.h"

int parse_line(char *line, Tokens *tokens) {
    tokens->count = 0;
    int i = 0;
    int total = (int)strlen(line);
    while (i < total) {
        while (i < total && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= total) {
            break;
        }
        int start = i;
        while (i < total && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (tokens->count >= MAX_TOKENS) {
            continue;
        }
        int len = i - start;
        if (len > TOKEN_LIMIT - 1) {
            len = TOKEN_LIMIT - 1;
        }
        memcpy(tokens->items[tokens->count], line + start, (size_t)len);
        tokens->items[tokens->count][len] = '\0';
        tokens->count += 1;
    }
    return tokens->count;
}

bool is_comment(const Tokens *tokens) {
    if (tokens->count == 0) {
        return true;
    }
    return tokens->items[0][0] == '#';
}

bool is_name(const char *tok) {
    int len = (int)strlen(tok);
    if (len == 0 || len > NAME_LIMIT) {
        return false;
    }
    char first = tok[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    int i = 1;
    while (i < len) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_integer(const char *tok, long long *out) {
    int len = (int)strlen(tok);
    if (len == 0) {
        return false;
    }
    int idx = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (idx >= len || len - idx > 10) {
        return false;
    }
    long long value = 0;
    int i = idx;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        i += 1;
    }
    value = value * sign;
    if (value > VALUE_LIMIT || value < -VALUE_LIMIT) {
        return false;
    }
    *out = value;
    return true;
}

long long trunc_div(long long a, long long b) {
    if (b == 0) {
        return 0;
    }
    bool negative = (a < 0) != (b < 0);
    long long left = a < 0 ? -a : a;
    long long right = b < 0 ? -b : b;
    long long q = left / right;
    if (negative && q != 0) {
        return -q;
    }
    return q;
}

const char *op_code(const char *tok) {
    char key[8];
    size_t len = strlen(tok);
    if (len >= sizeof(key)) {
        return "";
    }
    size_t i = 0;
    while (i < len) {
        key[i] = (char)toupper((unsigned char)tok[i]);
        i += 1;
    }
    key[len] = '\0';
    const char *codes[7] = {"ADD", "SUB", "MUL", "DIV", "MOD", "POW", "PCT"};
    int k = 0;
    while (k < 7) {
        if (strcmp(key, codes[k]) == 0) {
            return codes[k];
        }
        k += 1;
    }
    return "";
}

bool parse_bound(const char *tok, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_integer(tok, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
