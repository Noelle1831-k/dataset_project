#include "app.h"

int split_line(char *line, char *tok[], int max) {
    int n = 0;
    char *p = line;
    while (*p != '\0' && n < max) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        tok[n] = p;
        n += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' &&
               *p != '\r' && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

int parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *p = text;
    int negative = 0;
    if (*p == '+' || *p == '-') {
        negative = (*p == '-');
        p += 1;
    }
    size_t length = strlen(p);
    if (length == 0 || length > 10) {
        return 0;
    }
    long long value = 0;
    size_t i = 0;
    while (i < length) {
        char ch = p[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_range(const char *text, int lo, int hi, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int is_symptom(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t length = strlen(text);
    if (length > 32) {
        return 0;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                 ch == '_';
        if (!ok) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int is_selector(const char *text) {
    if (text == NULL) {
        return 0;
    }
    if (strcmp(text, "*") == 0) {
        return 1;
    }
    return is_symptom(text);
}

int starts_with(const char *text, const char *prefix) {
    size_t plen = strlen(prefix);
    size_t tlen = strlen(text);
    if (plen > tlen) {
        return 0;
    }
    size_t index = 0;
    while (index < plen) {
        if (text[index] != prefix[index]) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
