#include "app.h"

static const char *const MODULE_NAMES[3] = {"WEAPON", "SHIELD", "ENGINE"};

void split_tokens(const char *line, Tokens *tokens) {
    int i = 0;
    tokens->count = 0;
    tokens->overflow = false;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        int len = i - start;
        if (tokens->count < MAX_TOKENS) {
            if (len > MAX_TOKEN_LEN - 1) {
                len = MAX_TOKEN_LEN - 1;
            }
            memcpy(tokens->items[tokens->count], line + start, (size_t)len);
            tokens->items[tokens->count][len] = '\0';
            tokens->count += 1;
        } else {
            tokens->overflow = true;
        }
    }
}

bool parse_int(const char *tok, int *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = tok[0] == '-';
        start = 1;
        if (len == 1) {
            return false;
        }
    }
    long long value = 0;
    size_t i = start;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value <= 1000000000LL) {
            value = value * 10 + (long long)(ch - '0');
        }
        i += 1;
    }
    long long signed_value = negative ? -value : value;
    if (signed_value > 1000000000LL) {
        signed_value = 1000000001LL;
    }
    if (signed_value < -1000000000LL) {
        signed_value = -1000000001LL;
    }
    *out = (int)signed_value;
    return true;
}

bool in_range(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool valid_id(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > MAX_ID) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !letter && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

int kind_index(const char *tok) {
    int i = 0;
    while (i < 3) {
        if (strcmp(tok, KIND_NAMES[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int module_index(const char *tok) {
    int i = 0;
    while (i < 3) {
        if (strcmp(tok, MODULE_NAMES[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
