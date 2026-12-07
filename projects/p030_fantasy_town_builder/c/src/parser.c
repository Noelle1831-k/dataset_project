#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (is_space(*cursor)) {
        cursor += 1;
    }
    while (*cursor != '\0' && count < max_tokens) {
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        *cursor = '\0';
        cursor += 1;
        while (is_space(*cursor)) {
            cursor += 1;
        }
    }
    return count;
}

int parse_integer(const char *text, int low, int high, int *value) {
    long long total = 0;
    int sign = 1;
    int index = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '-') {
        sign = -1;
        index += 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        total = total * 10 + (text[index] - '0');
        if (total > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    total *= sign;
    if (total < low || total > high) {
        return 0;
    }
    *value = (int)total;
    return 1;
}

char *command_key(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
        index += 1;
    }
    return text;
}
