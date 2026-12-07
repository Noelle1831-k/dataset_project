#include "app.h"

int tokenize(char *line, char *toks[], int max_toks) {
    int n = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= max_toks) {
            break;
        }
        toks[n] = p;
        n++;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return n;
}

bool parse_signed(const char *tok, long long *out) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    int i = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    long long val = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (long long)(ch - '0');
        i++;
    }
    *out = sign * val;
    return true;
}

static bool in_range(long long val, long long lo, long long hi) {
    if (val < lo) {
        return false;
    }
    if (val > hi) {
        return false;
    }
    return true;
}

bool valid_category(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return false;
    }
    if (strlen(name) > 16) {
        return false;
    }
    int i = 0;
    while (name[i] != '\0') {
        char ch = name[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
        i++;
    }
    return true;
}

bool parse_id(const char *tok, int *out) {
    long long val = 0;
    if (!parse_signed(tok, &val)) {
        return false;
    }
    if (!in_range(val, 1, 100000)) {
        return false;
    }
    *out = (int)val;
    return true;
}

bool parse_amount(const char *tok, long long *out) {
    long long val = 0;
    if (!parse_signed(tok, &val)) {
        return false;
    }
    if (!in_range(val, 1, 100000000LL)) {
        return false;
    }
    *out = val;
    return true;
}

bool parse_day(const char *tok, int *out) {
    long long val = 0;
    if (!parse_signed(tok, &val)) {
        return false;
    }
    if (!in_range(val, 1, 31)) {
        return false;
    }
    *out = (int)val;
    return true;
}

bool parse_budget(const char *tok, long long *out) {
    long long val = 0;
    if (!parse_signed(tok, &val)) {
        return false;
    }
    if (!in_range(val, 0, 100000000LL)) {
        return false;
    }
    *out = val;
    return true;
}

bool parse_rank_k(const char *tok, int *out) {
    long long val = 0;
    if (!parse_signed(tok, &val)) {
        return false;
    }
    if (!in_range(val, 1, 50)) {
        return false;
    }
    *out = (int)val;
    return true;
}

void upper_copy(const char *src, char *dst, int cap) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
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
