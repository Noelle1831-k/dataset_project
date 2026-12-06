#include "app.h"

void tokenize_line(const char *line, Tokens *out) {
    size_t i = 0;
    int count = 0;
    out->count = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t len = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            if (len + 1 < TOKEN_LEN && count < MAX_TOKENS) {
                out->items[count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        if (count < MAX_TOKENS) {
            out->items[count][len] = '\0';
            count += 1;
        }
    }
    out->count = count;
}

int is_blank_line(const char *line) {
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t i = 0;
    long long sign = 1;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483648LL) {
            return 0;
        }
        i += 1;
    }
    value = value * sign;
    if (value < -2147483648LL || value > 2147483647LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_range(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_name(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 32) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

const char *parse_kind(const char *tok) {
    if (strcmp(tok, "SECURITY") == 0) {
        return "SECURITY";
    }
    if (strcmp(tok, "RETAIL") == 0) {
        return "RETAIL";
    }
    if (strcmp(tok, "SPORTS") == 0) {
        return "SPORTS";
    }
    return NULL;
}

const char *parse_scope(const char *tok) {
    if (strcmp(tok, "ALL") == 0) {
        return "ALL";
    }
    if (valid_name(tok)) {
        return tok;
    }
    return NULL;
}
