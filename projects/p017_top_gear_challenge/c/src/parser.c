#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

int parse_line(const char *line, TokenList *tokens) {
    int pos = 0;
    tokens->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            return -1;
        }
        int length = 0;
        while (line[pos] != '\0' && !is_space(line[pos])) {
            if (length >= TOKEN_LEN - 1) {
                return -1;
            }
            tokens->item[tokens->count][length] = line[pos];
            length += 1;
            pos += 1;
        }
        tokens->item[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return tokens->count;
}

int parse_int(const char *text, int low, int high, int *value) {
    int pos = 0;
    int sign = 1;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long number = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return 0;
        }
        pos += 1;
    }
    number *= sign;
    if (number < low || number > high) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int parse_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}
