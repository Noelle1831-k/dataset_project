#include "app.h"

void split_tokens(char *line, TokenList *tokens) {
    tokens->count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            break;
        }
        int start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        int length = index - start;
        if (length >= TOKEN_LEN) {
            length = TOKEN_LEN - 1;
        }
        memcpy(tokens->items[tokens->count], line + start, (size_t)length);
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
}

int parse_int(const char *token, long long *value) {
    const long long limit = 2147483647LL;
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
    long long magnitude = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (magnitude > (limit - digit) / 10) {
            return 0;
        }
        magnitude = magnitude * 10 + digit;
        index += 1;
    }
    *value = magnitude * sign;
    return 1;
}

char parse_dir(const char *token) {
    if (token == NULL || strlen(token) != 1) {
        return '\0';
    }
    char direction = token[0];
    if (direction == 'U' || direction == 'D' ||
        direction == 'L' || direction == 'R') {
        return direction;
    }
    return '\0';
}

int in_bounds(int width, int height, int x, int y) {
    return x >= 1 && x <= width && y >= 1 && y <= height;
}

char rotate_dir(char direction) {
    if (direction == 'U') {
        return 'R';
    }
    if (direction == 'R') {
        return 'D';
    }
    if (direction == 'D') {
        return 'L';
    }
    return 'U';
}
