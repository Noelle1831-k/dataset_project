#include "app.h"

void split_line(const char *line, Tokens *tokens) {
    size_t i = 0;
    tokens->count = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            break;
        }
        int used = 0;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            if (used < TOKEN_TEXT - 1) {
                tokens->words[tokens->count][used] = line[i];
                used += 1;
            }
            i += 1;
        }
        tokens->words[tokens->count][used] = '\0';
        tokens->count += 1;
    }
}

int parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t i = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        i = 1;
    }
    if (token[i] == '\0') {
        return 0;
    }
    long long value = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2147483647LL) {
            return 0;
        }
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int token_arity(const Tokens *tokens, int expected) {
    return tokens->count == expected;
}
