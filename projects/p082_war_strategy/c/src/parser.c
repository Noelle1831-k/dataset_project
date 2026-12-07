#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

void tokenize(const char *line, Tokens *tokens) {
    int index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int start = index;
        while (line[index] != '\0' && !is_space(line[index])) {
            index += 1;
        }
        int length = index - start;
        if (length >= TOKEN_LEN) {
            length = TOKEN_LEN - 1;
        }
        if (tokens->count < MAX_TOKENS) {
            memcpy(tokens->words[tokens->count], line + start, (size_t)length);
            tokens->words[tokens->count][length] = '\0';
            tokens->count += 1;
        }
    }
}

bool parse_int_strict(const char *token, int *out) {
    int index = 0;
    bool negative = false;
    long long value = 0;
    if (token[0] == '-') {
        negative = true;
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        value = value * 10 + (long long)(token[index] - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    *out = (int)value;
    return true;
}

bool arg_numbers(const Tokens *tokens, int count, int *out, const char **code) {
    if (tokens->count != count + 1) {
        *code = "BAD_ARGC";
        return false;
    }
    for (int index = 1; index <= count; index += 1) {
        if (!parse_int_strict(tokens->words[index], &out[index - 1])) {
            *code = "BAD_INT";
            return false;
        }
    }
    return true;
}

void error_line(const char *code, char *out) {
    strcpy(out, "ERR ");
    strcat(out, code);
}
