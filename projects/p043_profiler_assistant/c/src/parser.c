#include "app.h"

void tokens_split(const char *line, TokenList *out) {
    int i = 0;
    out->count = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i]) != 0) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != '\0' && isspace((unsigned char)line[i]) == 0) {
            i += 1;
        }
        int length = i - start;
        if (out->count < MAX_TOKENS) {
            if (length > MAX_NAME - 1) {
                length = MAX_NAME - 1;
            }
            memcpy(out->items[out->count], line + start, (size_t)length);
            out->items[out->count][length] = '\0';
            out->count += 1;
        }
    }
}

int line_is_blank(const char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (isspace((unsigned char)line[i]) == 0) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int_arg(const char *token, long long lo, long long hi, long long *value) {
    int start = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    int digits = 0;
    int i = start;
    while (token[i] != '\0') {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        digits += 1;
        i += 1;
    }
    if (digits > 18) {
        return 0;
    }
    long long parsed = strtoll(token, NULL, 10);
    if (parsed < lo || parsed > hi) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_ident_arg(const char *token, char *out, int cap) {
    int length = 0;
    if (token[0] == '\0') {
        return 0;
    }
    while (token[length] != '\0') {
        char ch = token[length];
        if ((unsigned char)ch < 33) {
            return 0;
        }
        if (ch == '|') {
            return 0;
        }
        length += 1;
    }
    if (length > 64 || length >= cap) {
        return 0;
    }
    memcpy(out, token, (size_t)length);
    out[length] = '\0';
    return 1;
}

int parse_bounds(const char *lo_token, const char *hi_token, long long lo,
                 long long hi, long long *first, long long *second) {
    long long low_value = 0;
    long long high_value = 0;
    if (parse_int_arg(lo_token, lo, hi, &low_value) == 0) {
        return 0;
    }
    if (parse_int_arg(hi_token, lo, hi, &high_value) == 0) {
        return 0;
    }
    if (low_value > high_value) {
        return 0;
    }
    *first = low_value;
    *second = high_value;
    return 1;
}
