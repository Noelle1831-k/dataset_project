#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_int(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return 0;
        }
        index += 1;
    }
    *out = (int)(negative ? -value : value);
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *out) {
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
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return 0;
        }
        index += 1;
    }
    return 1;
}
