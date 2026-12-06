#include "app.h"

void tokens_init(Tokens *tokens) {
    tokens->count = 0;
}

void lb_push(LineBuf *buf, const char *text) {
    if (buf->count >= MAX_ENEMIES + 4) {
        return;
    }
    snprintf(buf->lines[buf->count], LINE_LEN, "%s", text);
    buf->count += 1;
}

void tokenize_line(const char *line, Tokens *tokens) {
    tokens_init(tokens);
    const char *cursor = line;
    while (*cursor != '\0' && tokens->count < MAX_TOKENS) {
        if (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
            continue;
        }
        size_t length = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            if (length < TOKEN_LEN - 1) {
                tokens->tokens[tokens->count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens->tokens[tokens->count][length] = '\0';
        tokens->count += 1;
    }
}

bool parse_int(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+') {
        start = 1;
    } else if (text[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    long long acc = 0;
    for (size_t index = start; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483647LL) {
            return false;
        }
    }
    *value = (int)(sign * acc);
    return true;
}

bool in_range(int value, int low, int high) {
    return low <= value && value <= high;
}
