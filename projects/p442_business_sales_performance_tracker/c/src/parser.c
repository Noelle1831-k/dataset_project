#include "app.h"

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0' && count < max) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n' || *cursor == '\f' || *cursor == '\v') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int len = 0;
        while (*cursor != '\0' && !(*cursor == ' ' || *cursor == '\t' ||
               *cursor == '\r' || *cursor == '\n' || *cursor == '\f' ||
               *cursor == '\v')) {
            if (len < TOKEN_MAX - 1) {
                tokens[count][len] = *cursor;
                len += 1;
            }
            cursor += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool is_ident(const char *tok) {
    int len = (int)strlen(tok);
    if (len == 0 || len > IDENT_MAX) {
        return false;
    }
    for (int i = 0; i < len; ++i) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *tok, long long *value) {
    int len = (int)strlen(tok);
    if (len == 0) {
        return false;
    }
    int idx = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (idx >= len) {
        return false;
    }
    long long acc = 0;
    while (idx < len) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (acc > 900000000000000000LL) {
            return false;
        }
        acc = acc * 10 + digit;
        idx += 1;
    }
    *value = acc * sign;
    return true;
}

const char *check_ident(const char *tok, char *value) {
    if (!is_ident(tok)) {
        return "ERR ARG";
    }
    snprintf(value, IDENT_MAX + 1, "%s", tok);
    return "OK";
}

const char *check_amount(const char *tok, long long high, long long *value) {
    long long parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return "ERR ARG";
    }
    if (parsed < 0 || parsed > high) {
        return "ERR RANGE";
    }
    *value = parsed;
    return "OK";
}

const char *check_units(const char *tok, int *value) {
    long long parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return "ERR ARG";
    }
    if (parsed < 0 || parsed > UNITS_MAX) {
        return "ERR RANGE";
    }
    *value = (int)parsed;
    return "OK";
}

const char *check_month(const char *tok, bool allow_zero, int *value) {
    long long parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return "ERR ARG";
    }
    int low = allow_zero ? 0 : MONTH_MIN;
    if (parsed < low || parsed > MONTH_MAX) {
        return "ERR RANGE";
    }
    *value = (int)parsed;
    return "OK";
}

int arity(int token_count) {
    return token_count - 1;
}
