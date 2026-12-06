#include "app.h"

#define MAX_ABS_INT 1000000000LL

int split_tokens(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int len = 0;
    int i = 0;
    while (1) {
        char ch = line[i];
        if (ch == '\0' || ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                if (count < max_tokens) {
                    tokens[count][len] = '\0';
                    count += 1;
                    len = 0;
                } else {
                    len = 0;
                }
            }
            if (ch == '\0') {
                break;
            }
        } else if (count < max_tokens && len < MAX_TOKEN - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
        i += 1;
    }
    return count;
}

static int is_digits(const char *text) {
    int i = 0;
    if (text[0] == '\0') {
        return 0;
    }
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int(const char *text, long long *out) {
    size_t size = strlen(text);
    if (size == 0 || size > 12) {
        return 0;
    }
    int negative = 0;
    const char *body = text;
    long long value = 0;
    if (body[0] == '-') {
        negative = 1;
        body += 1;
        if (body[0] == '\0') {
            return 0;
        }
    }
    if (!is_digits(body)) {
        return 0;
    }
    while (body[0] != '\0') {
        value = value * 10 + (body[0] - '0');
        if (value > MAX_ABS_INT) {
            return 0;
        }
        body += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int is_valid_id(const char *text) {
    size_t size = strlen(text);
    if (size == 0 || size > 16) {
        return 0;
    }
    for (size_t i = 0; i < size; i += 1) {
        char ch = text[i];
        int alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
            || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int is_valid_category(const char *text) {
    size_t size = strlen(text);
    if (size == 0 || size > 12) {
        return 0;
    }
    for (size_t i = 0; i < size; i += 1) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        if (!lower && ch != '-') {
            return 0;
        }
    }
    return 1;
}

long long div_trunc(long long value, long long denom) {
    if (value >= 0) {
        return value / denom;
    }
    return -((-value) / denom);
}

long long clamp_ll(long long value, long long low, long long high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
