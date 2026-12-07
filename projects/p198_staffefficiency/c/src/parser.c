#include "app.h"

#include <ctype.h>

static int is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    if (ch == '_' || ch == '-') {
        return 1;
    }
    return 0;
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens + 1;
        }
        tokens[count] = p;
        count++;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

int token_count_is(int count, int expected) {
    if (count != expected) {
        return 0;
    }
    return 1;
}

int parse_int_token(const char *token, int low, int high, int *out) {
    long long value = 0;
    long long limit = 2147483647LL;
    int start = 0;
    int sign = 1;
    int i = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (i = start; token[i] != '\0'; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        value = value * 10 + (long long)(token[i] - '0');
        if (value > limit) {
            return 0;
        }
    }
    value = value * (long long)sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_word_token(const char *token, char *out, int max_len) {
    int len = 0;
    int i = 0;
    if (token == NULL) {
        return 0;
    }
    len = (int)strlen(token);
    if (len < 1 || len > max_len) {
        return 0;
    }
    for (i = 0; i < len; i++) {
        if (!is_word_char(token[i])) {
            return 0;
        }
    }
    for (i = 0; i < len; i++) {
        out[i] = token[i];
    }
    out[len] = '\0';
    return 1;
}

const char *err_name(int code) {
    if (code == ERR_ARG) {
        return "ARG";
    }
    if (code == ERR_NOT_INIT) {
        return "NOT_INIT";
    }
    if (code == ERR_DUP) {
        return "DUP";
    }
    if (code == ERR_CAP) {
        return "CAP";
    }
    if (code == ERR_NOEMP) {
        return "NOEMP";
    }
    if (code == ERR_BUSY) {
        return "BUSY";
    }
    if (code == ERR_BUDGET) {
        return "BUDGET";
    }
    if (code == ERR_STATE) {
        return "STATE";
    }
    if (code == ERR_CMD) {
        return "CMD";
    }
    return "STATE";
}
