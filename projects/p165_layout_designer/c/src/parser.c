#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

int tokenize(const char *line, char tokens[][TOKEN_MAX], int cap) {
    int count = 0;
    int fill = 0;
    size_t len = strlen(line);
    size_t i = 0;
    char current[TOKEN_MAX];
    while (i <= len) {
        char ch = (i < len) ? line[i] : ' ';
        if (is_space(ch)) {
            if (fill > 0) {
                if (count < cap) {
                    current[fill] = '\0';
                    memcpy(tokens[count], current, (size_t)fill + 1);
                    count += 1;
                }
                fill = 0;
            }
        } else if (fill < TOKEN_MAX - 1) {
            current[fill] = ch;
            fill += 1;
        }
        i += 1;
    }
    return count;
}

void command_name(char tokens[][TOKEN_MAX], int count, char *out) {
    size_t i;
    size_t len;
    if (count <= 0) {
        out[0] = '\0';
        return;
    }
    len = strlen(tokens[0]);
    for (i = 0; i < len && i < NAME_MAX - 1; i += 1) {
        char ch = tokens[0][i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 'a' + 'A');
        } else {
            out[i] = ch;
        }
    }
    out[i] = '\0';
}

int parse_int(const char *tok, int lo, int hi, int *value) {
    size_t len = strlen(tok);
    size_t start = 0;
    size_t digits;
    size_t i;
    bool negative = false;
    int magnitude = 0;
    if (len == 0) {
        return SYNTAX_STATUS;
    }
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    }
    digits = len - start;
    if (digits == 0 || digits > MAX_TOKEN_LEN) {
        return SYNTAX_STATUS;
    }
    for (i = start; i < len; i += 1) {
        if (!is_digit(tok[i])) {
            return SYNTAX_STATUS;
        }
        magnitude = magnitude * 10 + (int)(tok[i] - '0');
    }
    *value = negative ? -magnitude : magnitude;
    if (*value < lo || *value > hi) {
        return RANGE_STATUS;
    }
    return OK_STATUS;
}

bool valid_id(const char *tok) {
    size_t len = strlen(tok);
    size_t i;
    if (len == 0 || len > (size_t)ID_MAX_LEN) {
        return false;
    }
    if (!is_alpha(tok[0]) && !is_digit(tok[0])) {
        return false;
    }
    for (i = 1; i < len; i += 1) {
        char ch = tok[i];
        if (is_alpha(ch) || is_digit(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-' || ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

const char *int_error(int status) {
    if (status == RANGE_STATUS) {
        return "ERR RANGE";
    }
    return "ERR ARG";
}
