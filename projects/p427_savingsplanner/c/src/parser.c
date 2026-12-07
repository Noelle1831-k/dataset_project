#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int n = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= max_tokens) {
            break;
        }
        tokens[n] = p;
        n += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

int parse_int(const char *text, long long *out) {
    size_t len = strlen(text);
    if (len == 0 || len > 18) {
        return 0;
    }
    size_t pos = 0;
    int neg = 0;
    if (text[0] == '+') {
        pos = 1;
    } else if (text[0] == '-') {
        neg = 1;
        pos = 1;
    }
    if (pos >= len) {
        return 0;
    }
    long long value = 0;
    while (pos < len) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        pos += 1;
    }
    if (neg) {
        value = -value;
    }
    if (value > INT_LIMIT || value < -INT_LIMIT) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_positive(const char *text, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value <= 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *text) {
    size_t len = strlen(text);
    size_t i = 0;
    if (len < 1 || len > MAX_TOKEN) {
        return 0;
    }
    while (i < len) {
        char ch = text[i];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_name(const char *text) {
    size_t len = strlen(text);
    size_t i = 0;
    if (len < 1 || len > MAX_TOKEN) {
        return 0;
    }
    while (i < len) {
        char ch = text[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            return 0;
        }
        i += 1;
    }
    return 1;
}
