#include "app.h"

int parse_int(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long magnitude = 0;
    size_t index = start;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (magnitude <= 1000000000LL) {
            magnitude = magnitude * 10 + (ch - '0');
        }
        index += 1;
    }
    *value = negative ? -magnitude : magnitude;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_integers(char **tokens, int count, long long *values) {
    int index = 0;
    while (index < count) {
        if (!parse_int(tokens[index], &values[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
