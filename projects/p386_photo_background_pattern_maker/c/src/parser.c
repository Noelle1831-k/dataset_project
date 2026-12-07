#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && is_space_char(*p)) {
            p++;
        }
        if (*p == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = p;
        count++;
        while (*p != '\0' && !is_space_char(*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

bool parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    long long value = 0;
    size_t i = start;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return false;
        }
        i++;
    }
    *out = value * sign;
    return true;
}

int parse_style(const char *tok) {
    if (strcmp(tok, "grid") == 0) {
        return 1;
    }
    if (strcmp(tok, "dots") == 0) {
        return 2;
    }
    if (strcmp(tok, "stripes") == 0) {
        return 3;
    }
    if (strcmp(tok, "checker") == 0) {
        return 4;
    }
    if (strcmp(tok, "weave") == 0) {
        return 5;
    }
    return -1;
}

long long hash_token(const char *tok) {
    long long h = 0;
    size_t i = 0;
    while (tok[i] != '\0') {
        h = (h * 131 + (long long)tok[i]) % HASH_MOD;
        i++;
    }
    return h;
}

bool parse_color(const char *tok, long long *out) {
    size_t len = strlen(tok);
    if (len < 1 || len > 16) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '#') {
            return false;
        }
    }
    *out = hash_token(tok);
    return true;
}

void out_printf(char *out, size_t cap, const char *fmt, ...) {
    size_t used = strlen(out);
    if (used >= cap - 1) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out + used, cap - used, fmt, args);
    va_end(args);
}
