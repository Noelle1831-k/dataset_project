#include "app.h"

bool parse_int(const char *tok, long long *out) {
    if (tok == NULL) {
        return false;
    }
    int len = (int)strlen(tok);
    if (len == 0) {
        return false;
    }
    int start = 0;
    int neg = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = (tok[0] == '-');
        start = 1;
        if (len == 1) {
            return false;
        }
    }
    long long val = 0;
    int digits = 0;
    int i = start;
    while (i < len) {
        char c = tok[i];
        if (c < '0' || c > '9') {
            return false;
        }
        val = val * 10 + (long long)(c - '0');
        digits++;
        if (digits > 12) {
            return false;
        }
        i++;
    }
    if (digits == 0) {
        return false;
    }
    *out = neg ? -val : val;
    return true;
}

bool parse_positive(const char *tok, long long *out) {
    long long v = 0;
    if (!parse_int(tok, &v)) {
        return false;
    }
    if (v <= 0) {
        return false;
    }
    *out = v;
    return true;
}

bool parse_nonneg(const char *tok, long long *out) {
    long long v = 0;
    if (!parse_int(tok, &v)) {
        return false;
    }
    if (v < 0) {
        return false;
    }
    *out = v;
    return true;
}

bool valid_field(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    int len = (int)strlen(tok);
    if (len == 0 || len > FIELD_MAX) {
        return false;
    }
    int i = 0;
    while (i < len) {
        char c = tok[i];
        bool digit = (c >= '0' && c <= '9');
        bool upper = (c >= 'A' && c <= 'Z');
        bool lower = (c >= 'a' && c <= 'z');
        if (!digit && !upper && !lower && c != '_' && c != '-') {
            return false;
        }
        i++;
    }
    return true;
}

int parse_state(const char *tok) {
    if (tok == NULL) {
        return -1;
    }
    if (strcmp(tok, "OPEN") == 0) {
        return 0;
    }
    if (strcmp(tok, "LOCKED") == 0) {
        return 1;
    }
    if (strcmp(tok, "ARCHIVED") == 0) {
        return 2;
    }
    return -1;
}

int split_line(char *buf, char **parts, int max_parts) {
    int n = 0;
    char *p = buf;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= max_parts) {
            break;
        }
        char *start = p;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
        parts[n] = start;
        n++;
    }
    return n;
}
