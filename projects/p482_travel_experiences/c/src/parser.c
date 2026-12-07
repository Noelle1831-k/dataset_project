#include "app.h"

const char *CATEGORY_NAMES[5] = {
    "adventure", "culture", "cuisine", "wellness", "nature"
};

static const char *FIELD_NAMES[7] = {
    "name", "category", "locality", "duration", "cost", "seats", "rating"
};

void tokenize_line(const char *line, Tokens *out) {
    const char *p = line;
    int total = 0;
    out->count = 0;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        int len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (total < MAX_TOKENS && len < TOKEN_LEN - 1) {
                out->tok[total][len] = *p;
                len += 1;
            }
            p += 1;
        }
        if (total < MAX_TOKENS) {
            out->tok[total][len] = '\0';
        }
        total += 1;
    }
    out->count = total;
}

int parse_int(const char *tok, long long lo, long long hi, long long *out) {
    int i = 0;
    bool negative = false;
    long long value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_token(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > 24) {
        return 0;
    }
    for (int i = 0; i < len; i += 1) {
        unsigned char ch = (unsigned char)tok[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int category_index(const char *tok) {
    for (int i = 0; i < 5; i += 1) {
        if (strcmp(tok, CATEGORY_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int valid_category(const char *tok) {
    return category_index(tok) >= 0;
}

int valid_field(const char *tok) {
    for (int i = 0; i < 7; i += 1) {
        if (strcmp(tok, FIELD_NAMES[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
