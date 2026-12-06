#include "app.h"

static bool is_alpha_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    char *hash = strchr(line, '#');
    if (hash != NULL) {
        *hash = '\0';
    }
    while (*p != '\0' && count < max_tokens) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !(*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

bool valid_id(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len > GFX_MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = tok[i];
        if (!(is_alpha_char(ch) || is_digit_char(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool valid_token(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len > GFX_MAX_TOKEN || strcmp(tok, "-") == 0) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = tok[i];
        if (ch == '#' || ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *tok, long long *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        if (len == 1) {
            return false;
        }
        start = 1;
    }
    for (size_t i = start; i < len; ++i) {
        if (!is_digit_char(tok[i])) {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < len; ++i) {
        value = value * 10 + (long long)(tok[i] - '0');
    }
    if (tok[0] == '-') {
        value = -value;
    }
    *out = value;
    return true;
}

bool parse_ranged(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}
