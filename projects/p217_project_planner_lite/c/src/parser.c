#include "app.h"

void result_clear(Result *result) {
    result->count = 0;
}

void result_add(Result *result, const char *format, ...) {
    if (result->count >= RESULT_MAX) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(result->lines[result->count], LINE_TEXT, format, args);
    va_end(args);
    result->count += 1;
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int is_int_token(const char *token) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int start = 0;
    if (token[0] == '-' || token[0] == '+') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    int length = 0;
    for (int i = start; token[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)token[i])) {
            return 0;
        }
        length += 1;
    }
    return length <= 10;
}

int parse_integer(const char *token, long long *value) {
    if (!is_int_token(token)) {
        return 0;
    }
    int start = 0;
    int negative = 0;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    long long number = 0;
    for (int i = start; token[i] != '\0'; i += 1) {
        number = number * 10 + (token[i] - '0');
    }
    *value = negative ? -number : number;
    return 1;
}

int parse_bounded(const char *token, long long low, long long high, long long *value) {
    long long number = 0;
    if (!parse_integer(token, &number)) {
        return 0;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = number;
    return 1;
}

int valid_arity(int token_count, int expected) {
    return token_count == expected;
}

void to_upper(char *text) {
    for (int i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

void to_lower(char *text) {
    for (int i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}
