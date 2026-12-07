#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_ws(char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int count = 0;
    int i = 0;
    int n = (int)strlen(line);
    while (i < n) {
        while (i < n && is_space_char(line[i])) {
            i += 1;
        }
        int start = i;
        while (i < n && !is_space_char(line[i])) {
            i += 1;
        }
        if (i > start && count < max_tokens) {
            int length = i - start;
            if (length > TOKEN_SIZE - 1) {
                length = TOKEN_SIZE - 1;
            }
            memcpy(tokens[count], line + start, (size_t)length);
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

bool parse_int_token(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    int length = (int)strlen(tok);
    if (start >= length || length - start > 9) {
        return false;
    }
    long long value = 0;
    int i = start;
    while (i < length) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (start == 1 && tok[0] == '-') {
        value = -value;
    }
    *out = value;
    return true;
}

bool valid_name(const char *name) {
    if (name == NULL) {
        return false;
    }
    int length = (int)strlen(name);
    if (length == 0 || length > MAX_NAME) {
        return false;
    }
    char first = name[0];
    bool first_ok = (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z');
    if (!first_ok) {
        return false;
    }
    int i = 1;
    while (i < length) {
        char ch = name[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool other = (ch >= '0' && ch <= '9') || ch == '_';
        if (!letter && !other) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_cap(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_int_token(tok, &value) || value < 1 || value > MAX_CAP) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_value(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_int_token(tok, &value) || value < MIN_VALUE || value > MAX_VALUE) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_positive(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_int_token(tok, &value) || value <= 0) {
        return false;
    }
    *out = value;
    return true;
}
