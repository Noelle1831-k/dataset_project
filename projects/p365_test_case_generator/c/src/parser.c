#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            if (len < MAX_TOKEN - 1) {
                tokens[count][len] = line[i];
                len++;
            }
            i++;
        }
        tokens[count][len] = '\0';
        count++;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int i = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    long long val = 0;
    for (int j = i; tok[j] != '\0'; j++) {
        if (tok[j] < '0' || tok[j] > '9') {
            return false;
        }
        val = val * 10 + (tok[j] - '0');
        if (val > 2000000000LL) {
            return false;
        }
    }
    *out = (int)(neg ? -val : val);
    return true;
}

int parse_kind(const char *tok) {
    static const char *names[4] = {"UNIT", "EDGE", "ERR", "PERF"};
    for (int i = 0; i < 4; i++) {
        if (strcmp(tok, names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *kind_name(int idx) {
    static const char *names[4] = {"UNIT", "EDGE", "ERR", "PERF"};
    if (idx < 0 || idx >= 4) {
        return "?";
    }
    return names[idx];
}

bool valid_name(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_vector(char tokens[][MAX_TOKEN], int start, int n, int arity, int *out) {
    if (n - start != arity) {
        return false;
    }
    for (int i = 0; i < arity; i++) {
        int v = 0;
        if (!parse_int(tokens[start + i], &v)) {
            return false;
        }
        if (v < MIN_ARG || v > MAX_ARG) {
            return false;
        }
        out[i] = v;
    }
    return true;
}

bool parse_range(const char *lo_tok, const char *hi_tok, int *lo_out, int *hi_out) {
    int lo = 0;
    int hi = 0;
    if (!parse_int(lo_tok, &lo) || !parse_int(hi_tok, &hi)) {
        return false;
    }
    if (lo < MIN_ARG || lo > MAX_ARG || hi < MIN_ARG || hi > MAX_ARG) {
        return false;
    }
    if (lo > hi) {
        return false;
    }
    *lo_out = lo;
    *hi_out = hi;
    return true;
}

void append_str(char *dst, size_t cap, const char *src) {
    size_t used = strlen(dst);
    size_t add = strlen(src);
    if (used + 1 >= cap) {
        return;
    }
    if (used + add >= cap) {
        add = cap - used - 1;
    }
    if (add > 0) {
        memcpy(dst + used, src, add);
        dst[used + add] = '\0';
    }
}
