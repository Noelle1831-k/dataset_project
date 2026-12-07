#include "app.h"

int tokenize(const char *line, char (*tokens)[TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t start = i;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t length = i - start;
        if (count < max_tokens) {
            if (length >= TOKEN_MAX) {
                length = TOKEN_MAX - 1;
            }
            memcpy(tokens[count], line + start, length);
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

bool is_digits(const char *text) {
    if (text[0] == '\0') {
        return false;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_positive(const char *token, long long *value) {
    if (!is_digits(token)) {
        return false;
    }
    long long total = 0;
    size_t i = 0;
    while (token[i] != '\0') {
        total = total * 10 + (token[i] - '0');
        if (total > VALUE_MAX) {
            return false;
        }
        i += 1;
    }
    *value = total;
    return true;
}

bool is_name(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > NAME_MAX) {
        return false;
    }
    size_t i = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

int type_index(const char *token) {
    int i = 0;
    while (i < 5) {
        if (strcmp(token, TYPE_NAMES[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

bool is_type(const char *token) {
    return type_index(token) >= 0;
}

long long clamp_nonneg(long long value) {
    if (value > 0) {
        return value;
    }
    return 0;
}
