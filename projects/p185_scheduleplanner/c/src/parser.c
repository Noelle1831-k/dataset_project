#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int pos = 0;
    size_t i = 0;
    size_t len = strlen(line);
    for (i = 0; i < len; i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (pos > 0) {
                tokens[count][pos] = '\0';
                count += 1;
                pos = 0;
                if (count >= max_tokens) {
                    return count;
                }
            }
        } else {
            if (pos < TOKEN_LEN - 1) {
                tokens[count][pos] = ch;
                pos += 1;
            }
        }
    }
    if (pos > 0 && count < max_tokens) {
        tokens[count][pos] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, long long *out) {
    size_t len = strlen(text);
    size_t pos = 0;
    size_t i = 0;
    long long value = 0;
    bool negative = false;
    if (len == 0 || len > 24) {
        return false;
    }
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= len) {
        return false;
    }
    for (i = pos; i < len; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    for (i = pos; i < len; i += 1) {
        value = value * 10 + (long long)(text[i] - '0');
        if (value > MAX_MAGNITUDE) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

bool valid_id(const char *text) {
    size_t i = 0;
    size_t len = strlen(text);
    if (len == 0 || len > 16) {
        return false;
    }
    for (i = 0; i < len; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit) {
            return false;
        }
    }
    return true;
}
