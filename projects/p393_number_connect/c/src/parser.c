#include "app.h"

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_int(const char *token, int *out) {
    if (token == NULL || out == NULL || token[0] == '\0') {
        return 0;
    }
    const char *cursor = token;
    int sign = 1;
    if (cursor[0] == '+' || cursor[0] == '-') {
        if (cursor[0] == '-') {
            sign = -1;
        }
        cursor += 1;
    }
    if (cursor[0] == '\0') {
        return 0;
    }
    long value = 0;
    while (cursor[0] != '\0') {
        char ch = cursor[0];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return 0;
        }
        cursor += 1;
    }
    value *= sign;
    if (value < -1000000 || value > 1000000) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_init(char *tokens[], int count, int *rows, int *cols, int *target) {
    if (count != 4) {
        return 0;
    }
    if (!parse_int(tokens[1], rows) || !parse_int(tokens[2], cols)) {
        return 0;
    }
    return parse_int(tokens[3], target);
}

int parse_set(char *tokens[], int count, int *r, int *c, int *value) {
    if (count != 4) {
        return 0;
    }
    if (!parse_int(tokens[1], r) || !parse_int(tokens[2], c)) {
        return 0;
    }
    return parse_int(tokens[3], value);
}

int parse_step(char *tokens[], int count, int *r, int *c) {
    if (count != 3) {
        return 0;
    }
    if (!parse_int(tokens[1], r)) {
        return 0;
    }
    return parse_int(tokens[2], c);
}

int parse_query(char *tokens[], int count, int *r1, int *c1, int *r2, int *c2) {
    if (count != 5) {
        return 0;
    }
    if (!parse_int(tokens[1], r1) || !parse_int(tokens[2], c1)) {
        return 0;
    }
    if (!parse_int(tokens[3], r2)) {
        return 0;
    }
    return parse_int(tokens[4], c2);
}

int parse_top(char *tokens[], int count, int *limit) {
    if (count != 2) {
        return 0;
    }
    return parse_int(tokens[1], limit);
}
