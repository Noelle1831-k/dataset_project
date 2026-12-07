#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int limit) {
    int count = 0;
    int len = 0;
    char current[TOKEN_MAX];
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                current[len] = '\0';
                if (count < limit) {
                    strcpy(tokens[count], current);
                }
                count += 1;
                len = 0;
            }
        } else if (len < TOKEN_MAX - 1) {
            current[len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0) {
        current[len] = '\0';
        if (count < limit) {
            strcpy(tokens[count], current);
        }
        count += 1;
    }
    if (count > limit) {
        count = limit;
    }
    return count;
}

bool parse_uint(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    long long value = 0;
    size_t i = start;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = (text[0] == '-') ? -value : value;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t len = strlen(text);
    if (len > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (alnum || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
