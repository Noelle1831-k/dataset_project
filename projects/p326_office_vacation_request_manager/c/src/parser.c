#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, Tokens *tk) {
    size_t pos = 0;
    size_t len = strlen(line);
    tk->count = 0;
    while (pos < len && tk->count < MAX_TOKENS) {
        while (pos < len && isspace((unsigned char)line[pos]) != 0) {
            pos += 1;
        }
        if (pos >= len) {
            break;
        }
        size_t start = pos;
        while (pos < len && isspace((unsigned char)line[pos]) == 0) {
            pos += 1;
        }
        size_t span = pos - start;
        if (span >= TOKEN_LEN) {
            span = TOKEN_LEN - 1;
        }
        memcpy(tk->tokens[tk->count], line + start, span);
        tk->tokens[tk->count][span] = '\0';
        tk->count += 1;
    }
    return tk->count;
}

int parse_int(const char *tok, int lo, int hi, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t idx = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (tok[idx] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[idx] != '\0') {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
        idx += 1;
    }
    value *= sign;
    if (value < lo || value > hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_emp(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 24) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = (ch >= '0' && ch <= '9');
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_kind(const char *tok) {
    if (tok == NULL) {
        return -1;
    }
    if (strcmp(tok, "ANNUAL") == 0) {
        return KIND_ANNUAL;
    }
    if (strcmp(tok, "SICK") == 0) {
        return KIND_SICK;
    }
    if (strcmp(tok, "UNPAID") == 0) {
        return KIND_UNPAID;
    }
    return -1;
}

int parse_status(const char *tok) {
    if (tok == NULL) {
        return -1;
    }
    if (strcmp(tok, "PENDING") == 0) {
        return ST_PENDING;
    }
    if (strcmp(tok, "APPROVED") == 0) {
        return ST_APPROVED;
    }
    if (strcmp(tok, "REJECTED") == 0) {
        return ST_REJECTED;
    }
    return -1;
}

int parse_filter(const char *tok, int kind_domain, int *value) {
    if (tok == NULL) {
        *value = -1;
        return 0;
    }
    if (strcmp(tok, "ALL") == 0 || strcmp(tok, "ANY") == 0 || strcmp(tok, "*") == 0) {
        *value = -1;
        return 1;
    }
    if (kind_domain != 0) {
        int kind = parse_kind(tok);
        if (kind >= 0) {
            *value = kind;
            return 1;
        }
    } else {
        int status = parse_status(tok);
        if (status >= 0) {
            *value = status;
            return 1;
        }
    }
    *value = -1;
    return 0;
}

const char *kind_name(int kind) {
    if (kind == KIND_ANNUAL) {
        return "ANNUAL";
    }
    if (kind == KIND_SICK) {
        return "SICK";
    }
    return "UNPAID";
}

const char *status_name(int status) {
    if (status == ST_PENDING) {
        return "PENDING";
    }
    if (status == ST_APPROVED) {
        return "APPROVED";
    }
    return "REJECTED";
}
