#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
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
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_integer(const char *token, long long *value) {
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long acc = 0;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (acc > (MAX_INT - digit) / 10) {
            return false;
        }
        acc = acc * 10 + digit;
        cursor += 1;
    }
    *value = negative ? -acc : acc;
    return true;
}

bool parse_nonneg(const char *token, long long *value) {
    long long parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_positive(const char *token, long long *value) {
    long long parsed = 0;
    if (!parse_nonneg(token, &parsed)) {
        return false;
    }
    if (parsed <= 0) {
        return false;
    }
    *value = parsed;
    return true;
}

bool token_ok(const char *token) {
    size_t length = strlen(token);
    return length > 0 && length < MAX_TOKEN_LEN;
}

bool copy_token(char *dest, const char *source) {
    size_t length = strlen(source);
    if (length >= MAX_TOKEN_LEN) {
        return false;
    }
    memcpy(dest, source, length + 1);
    return true;
}

bool has_arity(int count, int expected) {
    return count == expected;
}

void uppercase_token(char *token) {
    while (*token != '\0') {
        *token = (char)toupper((unsigned char)*token);
        token += 1;
    }
}

void print_error(const char *code) {
    printf("ERR %s\n", code);
}
