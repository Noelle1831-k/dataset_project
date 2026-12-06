#include "app.h"

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        tokens[count] = start;
        count += 1;
    }
    return count;
}

int is_digit_text(const char *text) {
    size_t start = 0;
    size_t length = strlen(text);
    if (length == 0) {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    size_t index;
    for (index = start; index < length; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *token, int low, int high, int *out) {
    size_t length;
    size_t start;
    size_t index;
    long long value = 0;
    int negative;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length > MAX_TOKEN || !is_digit_text(token)) {
        return 0;
    }
    negative = token[0] == '-';
    start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    for (index = start; index < length; index += 1) {
        value = value * 10 + (long long)(token[index] - '0');
        if (value > 1000000000LL) {
            return 0;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_pid(const char *token, char *out) {
    size_t length;
    size_t index;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length < 2 || length > MAX_TOKEN) {
        return 0;
    }
    if (token[0] != 'P') {
        return 0;
    }
    for (index = 1; index < length; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
    }
    if (length > 2 && token[1] == '0') {
        return 0;
    }
    memcpy(out, token, length + 1);
    return 1;
}

void upper_token(char *token) {
    size_t index = 0;
    while (token[index] != '\0') {
        token[index] = (char)toupper((unsigned char)token[index]);
        index += 1;
    }
}

void lower_token(char *token) {
    size_t index = 0;
    while (token[index] != '\0') {
        token[index] = (char)tolower((unsigned char)token[index]);
        index += 1;
    }
}

int arity(int ntok, int expected) {
    return ntok == expected;
}
