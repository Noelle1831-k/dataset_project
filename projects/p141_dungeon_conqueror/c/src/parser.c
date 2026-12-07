#include "app.h"

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
        }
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

int parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2147483647LL) {
            return 0;
        }
        index += 1;
    }
    *value = (int)(parsed * sign);
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

void emit_err(const char *code) {
    printf("ERR %s\n", code);
}
