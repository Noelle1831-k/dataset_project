#include "app.h"

static const char ID_ALLOWED[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !is_space(*cursor)) {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = *cursor;
                ++length;
            }
            ++cursor;
        }
        tokens[count][length] = '\0';
        ++count;
    }
    return count;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        if (strchr(ID_ALLOWED, text[i]) == NULL) {
            return 0;
        }
        ++i;
    }
    return 1;
}

int parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[1] == '\0') {
            return 0;
        }
        negative = token[0] == '-';
        start = 1;
    }
    size_t digits = strlen(token + start);
    if (digits > 10) {
        return 0;
    }
    long long magnitude = 0;
    size_t i = start;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        magnitude = magnitude * 10 + (ch - '0');
        ++i;
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < (long long)INT_MIN || magnitude > (long long)INT_MAX) {
        return 0;
    }
    *value = (int)magnitude;
    return 1;
}

int parse_params(char tokens[][TOKEN_LEN], int start, int count,
                 int *enemy, int *skill, int *time) {
    if (start + 3 != count) {
        return 0;
    }
    return parse_int(tokens[start], enemy) &&
           parse_int(tokens[start + 1], skill) &&
           parse_int(tokens[start + 2], time);
}

int in_param_range(int enemy, int skill, int time) {
    return enemy >= 1 && enemy <= 100 && skill >= 1 && skill <= 100 &&
           time >= 1 && time <= 1000;
}

int valid_grade(const char *token) {
    return strcmp(token, "S") == 0 || strcmp(token, "A") == 0 ||
           strcmp(token, "B") == 0 || strcmp(token, "C") == 0 ||
           strcmp(token, "D") == 0 || strcmp(token, "ALL") == 0;
}

int positive_k(const char *token, int *value) {
    int parsed = 0;
    if (!parse_int(token, &parsed)) {
        return 0;
    }
    if (parsed <= 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}
