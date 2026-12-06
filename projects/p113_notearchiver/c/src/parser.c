#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !is_space(*cursor) && length + 1 < TOKEN_LEN) {
            tokens[count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
    }
    return count;
}

int parse_uint(const char *text, int *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    long long number = 0;
    const char *cursor = text;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        number = number * 10 + (*cursor - '0');
        if (number > MAX_ID) {
            return 0;
        }
        cursor += 1;
    }
    *value = (int)number;
    return 1;
}

int parse_id(const char *text, int *value) {
    if (!parse_uint(text, value)) {
        return 0;
    }
    return *value > 0;
}

int valid_name(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > NAME_LIMIT) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int score_in_range(int value) {
    return value >= 0 && value <= MAX_SCORE;
}
