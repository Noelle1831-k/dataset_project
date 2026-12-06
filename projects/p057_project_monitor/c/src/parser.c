#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return 1;
    }
    if (ch == '\n' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

static int is_letter_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char tokens[][PM_TOKEN_LEN]) {
    int count = 0;
    int length = 0;
    char current[PM_TOKEN_LEN];
    int index = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        index += 1;
        if (is_space_char(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (count < PM_MAX_TOKENS) {
                    strcpy(tokens[count], current);
                }
                count += 1;
                length = 0;
            }
            continue;
        }
        if (length < PM_TOKEN_LEN - 1) {
            current[length] = ch;
            length += 1;
        }
    }
    if (length > 0) {
        current[length] = '\0';
        if (count < PM_MAX_TOKENS) {
            strcpy(tokens[count], current);
        }
        count += 1;
    }
    if (count > PM_MAX_TOKENS) {
        count = PM_MAX_TOKENS;
    }
    return count;
}

int parse_int(const char *token, int *out) {
    int index = 0;
    int sign = 1;
    long long total = 0;
    int digits = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        digits += 1;
        if (digits > 10) {
            return 0;
        }
        total = total * 10 + (long long)(ch - '0');
        index += 1;
    }
    if (digits == 0) {
        return 0;
    }
    total = total * (long long)sign;
    if (total < -(long long)PM_INT_LIMIT || total > (long long)PM_INT_LIMIT) {
        return 0;
    }
    *out = (int)total;
    return 1;
}

int parse_range(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(token, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > PM_ID_MAX_LEN) {
        return 0;
    }
    while (index < length) {
        char ch = token[index];
        if (is_letter_char(ch)) {
            index += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            index += 1;
            continue;
        }
        if (ch == '_') {
            index += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int pm_arity(int count, int expected) {
    return count == expected;
}
