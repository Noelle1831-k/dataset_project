#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    size_t idx = 0;
    size_t len = strlen(line);
    while (idx < len) {
        while (idx < len && is_space(line[idx])) {
            line[idx] = '\0';
            idx += 1;
        }
        if (idx >= len) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = line + idx;
        count += 1;
        while (idx < len && !is_space(line[idx])) {
            idx += 1;
        }
        if (idx < len) {
            line[idx] = '\0';
            idx += 1;
        }
    }
    return count;
}

bool is_id(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len >= ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (!(low || up || dig || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *tok, long long *out) {
    size_t len = strlen(tok);
    if (len == 0 || len > 9) {
        return false;
    }
    size_t idx = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        idx = 1;
    } else if (tok[0] == '+') {
        idx = 1;
    }
    if (idx >= len) {
        return false;
    }
    long long val = 0;
    while (idx < len) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        idx += 1;
    }
    *out = neg ? -val : val;
    return true;
}

bool parse_nonneg(const char *tok, long long *out) {
    long long val = 0;
    if (!parse_int(tok, &val)) {
        return false;
    }
    if (val < 0 || val > 1000000) {
        return false;
    }
    *out = val;
    return true;
}

bool arg_count(int ntokens, int want) {
    return ntokens - 1 == want;
}

bool parse_status(const char *tok, char *out, size_t cap) {
    if (strcmp(tok, "ALL") != 0 && strcmp(tok, "PENDING") != 0 && strcmp(tok, "EVALUATED") != 0) {
        return false;
    }
    snprintf(out, cap, "%s", tok);
    return true;
}
