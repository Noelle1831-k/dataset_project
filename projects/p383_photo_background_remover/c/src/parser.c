#include "app.h"

Err g_err;

int fail(const char *code, const char *detail) {
    snprintf(g_err.code, sizeof(g_err.code), "%s", code);
    g_err.has_detail = 0;
    g_err.detail[0] = '\0';
    if (detail != NULL && detail[0] != '\0') {
        snprintf(g_err.detail, sizeof(g_err.detail), "%s", detail);
        g_err.has_detail = 1;
    }
    return 0;
}

const char *err_render(void) {
    static char buffer[40];
    if (g_err.has_detail) {
        snprintf(buffer, sizeof(buffer), "ERR %s %s", g_err.code, g_err.detail);
    } else {
        snprintf(buffer, sizeof(buffer), "ERR %s", g_err.code);
    }
    return buffer;
}

int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        int len = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            if (count < MAX_TOKENS && len < TOKEN_LEN - 1) {
                tokens[count][len] = *p;
                len += 1;
            }
            p += 1;
        }
        if (count < MAX_TOKENS) {
            tokens[count][len] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    int i = 0;
    int sign = 1;
    if (tok == NULL) {
        return fail("ARGS", "");
    }
    if (tok[i] == '-') {
        sign = -1;
        i += 1;
    }
    if (tok[i] == '\0') {
        return fail("ARGS", "");
    }
    long long value = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return fail("ARGS", "");
        }
        if (value < 1000000000000000LL) {
            value = value * 10 + (ch - '0');
        }
        i += 1;
    }
    *out = value * sign;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    if (value < low || value > high) {
        return fail("RANGE", "");
    }
    return 1;
}

int valid_id(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 12) {
        return 0;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

int need_id(const char *text) {
    if (!valid_id(text)) {
        return fail("SYNTAX", "");
    }
    return 1;
}

int need_argc(int argc, int count) {
    if (argc != count) {
        return fail("ARGS", "");
    }
    return 1;
}
