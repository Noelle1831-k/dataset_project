#include "app.h"

int split_line(char *line, TokenList *tokens) {
    int count = 0;
    char *p = line;
    tokens->count = 0;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        size_t length = (size_t)(p - start);
        if (count < MAX_TOKENS) {
            if (length >= TOKEN_LEN) {
                length = TOKEN_LEN - 1;
            }
            memcpy(tokens->words[count], start, length);
            tokens->words[count][length] = '\0';
        }
        count += 1;
    }
    tokens->count = count;
    return count;
}

int parse_int_token(const char *text, long long *value) {
    const char *p = text;
    int sign = 1;
    if (*p == '+' || *p == '-') {
        if (*p == '-') {
            sign = -1;
        }
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    long long result = 0;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
        if (result < 1000000000000LL) {
            result = result * 10 + (long long)(*p - '0');
        }
        p += 1;
    }
    *value = result * sign;
    return 1;
}

int parse_ints(const TokenList *tokens, int expected, long long out[8]) {
    if (tokens->count != expected + 1) {
        return 0;
    }
    for (int i = 1; i <= expected; i += 1) {
        if (!parse_int_token(tokens->words[i], &out[i - 1])) {
            return 0;
        }
    }
    return 1;
}

const char *token_error(const TokenList *tokens, int expected) {
    if (tokens->count != expected + 1) {
        return "ERR ARGS";
    }
    long long values[8];
    if (!parse_ints(tokens, expected, values)) {
        return "ERR NOT_INT";
    }
    return NULL;
}

int valid_init(long long rows, long long cols, long long moves,
    long long level, long long seed) {
    if (rows < 3 || rows > MAX_DIM) {
        return 0;
    }
    if (cols < 3 || cols > MAX_DIM) {
        return 0;
    }
    if (moves < 1 || moves > 999) {
        return 0;
    }
    if (level < 1 || level > 9) {
        return 0;
    }
    return seed >= 0 && seed <= 99999;
}

int valid_rank(long long k) {
    return k >= 1 && k <= 100;
}
