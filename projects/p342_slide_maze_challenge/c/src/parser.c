#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int line_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *token, int low, int high) {
    if (token == NULL || token[0] == '\0' || strlen(token) > 9) {
        return -1;
    }
    long long value = 0;
    int index = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return -1;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    if (value < low || value > high) {
        return -1;
    }
    return (int)value;
}

int valid_id(const char *token) {
    if (token == NULL || token[0] == '\0' || strlen(token) > 32) {
        return 0;
    }
    int index = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_dir(const char *token) {
    if (token == NULL || token[1] != '\0') {
        return 0;
    }
    char ch = token[0];
    if (ch == 'U' || ch == 'D' || ch == 'L' || ch == 'R') {
        return ch;
    }
    return 0;
}
