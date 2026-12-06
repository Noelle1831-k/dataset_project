#include "app.h"

static int is_gap(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\v' || ch == '\f' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

void trim_text(const char *raw, char *out) {
    int begin = 0;
    int end = (int)strlen(raw);
    while (begin < end && is_gap(raw[begin])) {
        begin += 1;
    }
    while (end > begin && is_gap(raw[end - 1])) {
        end -= 1;
    }
    int span = end - begin;
    if (span > LINE_CAP - 1) {
        span = LINE_CAP - 1;
    }
    memcpy(out, raw + begin, (size_t)span);
    out[span] = '\0';
}

int split_tokens(const char *line, char tokens[][TOKEN_CAP]) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_gap(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !is_gap(line[index])) {
            if (length < TOKEN_CAP - 1) {
                tokens[count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

int is_word(const char *token, int limit) {
    int length = (int)strlen(token);
    if (length == 0 || length > limit) {
        return 0;
    }
    int i = 0;
    while (i < length) {
        char ch = token[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int is_id(const char *token) {
    return is_word(token, ID_LIMIT);
}

int is_name(const char *token) {
    return is_word(token, NAME_LIMIT);
}

int parse_int(const char *token, long long *out) {
    int length = (int)strlen(token);
    if (length == 0 || length > 9) {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (token[0] == '-') {
        negative = 1;
        index = 1;
        if (length == 1) {
            return 0;
        }
    }
    long long value = 0;
    while (index < length) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return 1;
}

int parse_ranged(const char *token, int low, int high, int *out) {
    long long value = 0;
    if (!parse_int(token, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}
