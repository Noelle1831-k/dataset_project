#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int_token(const char *token, int *value) {
    char *end = NULL;
    long parsed = 0;
    if (token == NULL || *token == '\0') {
        return 0;
    }
    parsed = strtol(token, &end, 10);
    if (end == token || *end != '\0') {
        return 0;
    }
    if (parsed < -2147483647L || parsed > 2147483647L) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_numbers(char **tokens, int count, int *values) {
    int i = 0;
    for (i = 1; i <= count; i += 1) {
        if (!parse_int_token(tokens[i], &values[i - 1])) {
            return 0;
        }
    }
    return 1;
}

int has_args(int argc, int expected) {
    return argc == expected + 1;
}

int is_color(int value) {
    return value >= 1 && value <= 9;
}

void to_upper_text(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        text[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
}

void print_error(const char *code) {
    printf("ERR %s\n", code);
}
