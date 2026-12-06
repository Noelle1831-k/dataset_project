#include "app.h"

int tokens_split(const char *line, char tok[MAXARGS][MAXTOK]) {
    int count = 0;
    int len = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        bool space = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
                      ch == '\f' || ch == '\v');
        if (space) {
            if (len > 0 && count < MAXARGS) {
                tok[count][len] = '\0';
                count += 1;
                len = 0;
            } else if (len > 0) {
                len = 0;
            }
        } else if (count < MAXARGS) {
            if (len < MAXTOK - 1) {
                tok[count][len] = ch;
                len += 1;
            }
        }
        i += 1;
    }
    if (len > 0 && count < MAXARGS) {
        tok[count][len] = '\0';
        count += 1;
    }
    return count;
}

int ident_ok(const char *s) {
    if (s == NULL) {
        return 0;
    }
    size_t n = strlen(s);
    if (n == 0 || n > 24) {
        return 0;
    }
    size_t i = 0;
    while (i < n) {
        char ch = s[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int int_parse(const char *s, ll *out) {
    if (s == NULL || s[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    ll sign = 1;
    if (s[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (s[0] == '+') {
        pos = 1;
    }
    size_t digits = strlen(s) - pos;
    if (digits == 0 || digits > 9) {
        return 0;
    }
    if (s[pos] == '0' && digits > 1) {
        return 0;
    }
    ll value = 0;
    size_t i = pos;
    while (s[i] != '\0') {
        char ch = s[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    *out = sign * value;
    return 1;
}

int uint_parse(const char *s, ll low, ll high, ll *out) {
    ll value = 0;
    if (!int_parse(s, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

void upper_copy(char *dst, const char *src, int cap) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}
