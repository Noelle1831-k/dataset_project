#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\f' || ch == '\v';
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && is_space(*cursor)) {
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

int parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0' || strlen(token + index) > MAX_DIGITS) {
        return 0;
    }
    long long accumulator = 0;
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
        accumulator = accumulator * 10 + (token[index] - '0');
        index += 1;
    }
    *value = (int)(sign * accumulator);
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_id(const char *token) {
    int length = (int)strlen(token);
    if (length < 1 || length > 15) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                 (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int valid_title(const char *token) {
    int length = (int)strlen(token);
    return length >= 1 && length <= 31;
}

int valid_style(const char *token) {
    return strcmp(token, "neon") == 0 || strcmp(token, "mono") == 0 ||
           strcmp(token, "magma") == 0 || strcmp(token, "ice") == 0;
}

int trunc_div(int num, int den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

long long isqrt_ll(long long value) {
    if (value <= 0) {
        return 0;
    }
    long long low = 0;
    long long high = 1;
    while (high * high <= value) {
        high *= 2;
    }
    while (low + 1 < high) {
        long long mid = (low + high) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}
