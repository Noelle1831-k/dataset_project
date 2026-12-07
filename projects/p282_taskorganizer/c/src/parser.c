#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return ch == '\v' || ch == '\f';
}

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int len = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        if (is_space_char(*cursor)) {
            if (len > 0) {
                if (count >= max_tokens) {
                    break;
                }
                tokens[count][len] = '\0';
                count += 1;
                len = 0;
            }
        } else if (len < TOKEN_LEN - 1) {
            tokens[count][len] = *cursor;
            len += 1;
        }
        cursor += 1;
    }
    if (len > 0 && count < max_tokens) {
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool is_ascii_alnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= '0' && ch <= '9';
}

bool valid_id(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len > 16) {
        return false;
    }
    size_t index = 0;
    while (index < len) {
        char ch = tok[index];
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_tag(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    return len <= 24;
}

bool parse_int(const char *tok, int *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        index = 1;
        if (index >= len) {
            return false;
        }
    }
    long long value = 0;
    while (index < len) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    *out = (int)(sign * value);
    return true;
}

bool parse_int_in(const char *tok, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(tok, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
