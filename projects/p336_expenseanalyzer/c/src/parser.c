#include "app.h"

int parse_int_token(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long acc = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 1000000001LL) {
            acc = 1000000001LL;
        }
        index += 1;
    }
    *value = (int)(negative ? -acc : acc);
    return 1;
}

int parse_positive_token(const char *token, int *value, const char **code) {
    int parsed = 0;
    if (!parse_int_token(token, &parsed)) {
        *code = "SYNTAX";
        return 0;
    }
    if (parsed <= 0 || parsed > MAX_AMOUNT) {
        *code = "ARG";
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_word_token(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t len = strlen(token);
    if (len == 0 || len > 40) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int split_line(char *raw, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = raw;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
    }
    return count;
}
