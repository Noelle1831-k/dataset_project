#include "app.h"

int split_fields(const char *line, char fields[][FIELD_MAX], int max_fields) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        if (count >= max_fields) {
            break;
        }
        size_t w = 0;
        while (i < len && !isspace((unsigned char)line[i])) {
            if (w + 1 < (size_t)FIELD_MAX) {
                fields[count][w] = line[i];
                w += 1;
            }
            i += 1;
        }
        fields[count][w] = '\0';
        count += 1;
    }
    return count;
}

void upper_token(const char *src, char *dst, size_t size) {
    size_t i = 0;
    if (size == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < size) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

bool parse_int(const char *tok, long long *out) {
    int idx = 0;
    long long sign = 1;
    long long value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (tok[idx] == '\0') {
        return false;
    }
    while (tok[idx] != '\0') {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_CAP) {
            return false;
        }
        idx += 1;
    }
    *out = sign * value;
    return true;
}

bool valid_token(const char *tok) {
    size_t len = 0;
    if (tok == NULL) {
        return false;
    }
    len = strlen(tok);
    if (len < 1 || len > (size_t)MAX_TOKEN) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool int_arg(const char *tok, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        print_err("ARG");
        return false;
    }
    if (!in_range(value, low, high)) {
        print_err("RANGE");
        return false;
    }
    *out = value;
    return true;
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
