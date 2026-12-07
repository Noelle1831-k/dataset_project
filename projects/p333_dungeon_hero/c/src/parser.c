#include "app.h"

int split_tokens(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    int used = 0;
    size_t i = 0;
    while (line[i] != '\0' && count < max_tokens) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v') {
            if (used > 0) {
                tokens[count][used] = '\0';
                count++;
                used = 0;
            }
        } else if (used < MAX_TOKEN_LEN - 1) {
            tokens[count][used] = ch;
            used++;
        }
        i++;
    }
    if (used > 0 && count < max_tokens) {
        tokens[count][used] = '\0';
        count++;
    }
    return count;
}

void upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 'a' + 'A');
        } else {
            dst[i] = ch;
        }
        i++;
    }
    dst[i] = '\0';
}

int parse_int(const char *text, int *out) {
    int pos = 0;
    long long sign = 1;
    long long value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        pos++;
    }
    *out = (int)(value * sign);
    return 1;
}

int in_range(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *text) {
    size_t len;
    size_t i;
    if (text == NULL) {
        return 0;
    }
    len = strlen(text);
    if (len < 1 || len > MAX_ID_LEN) {
        return 0;
    }
    for (i = 0; i < len; i++) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}
