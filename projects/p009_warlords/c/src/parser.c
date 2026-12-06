#include "app.h"

static int parser_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

int parser_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    size_t pos = 0;
    int count = 0;
    size_t length = strlen(line);
    while (pos < length) {
        while (pos < length && parser_is_space(line[pos])) {
            pos += 1;
        }
        if (pos >= length) {
            break;
        }
        size_t start = pos;
        while (pos < length && !parser_is_space(line[pos])) {
            pos += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t span = pos - start;
        if (span >= (size_t)TOKEN_LEN) {
            span = (size_t)TOKEN_LEN - 1;
        }
        memcpy(tokens[count], line + start, span);
        tokens[count][span] = '\0';
        count += 1;
    }
    return count;
}

int parser_is_ident(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 32) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        int digit = ch >= 48 && ch <= 57;
        int upper = ch >= 65 && ch <= 90;
        int lower = ch >= 97 && ch <= 122;
        if (!(digit || upper || lower || ch == 95)) {
            return 0;
        }
    }
    return 1;
}

int parser_parse_bounded(const char *text, int low, int high, int *value) {
    size_t length = strlen(text);
    if (length == 0) {
        return 0;
    }
    size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start == length) {
        return 0;
    }
    long long parsed = 0;
    for (size_t pos = start; pos < length; pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000001) {
            return 0;
        }
    }
    parsed = sign * parsed;
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parser_is_terrain(const char *text) {
    return strcmp(text, "plains") == 0 || strcmp(text, "hills") == 0 ||
           strcmp(text, "forest") == 0 || strcmp(text, "capital") == 0;
}

int parser_parse_positive(const char *text, int *value) {
    return parser_parse_bounded(text, 1, 1000000, value);
}

int parser_parse_amount(const char *text, int *value) {
    return parser_parse_bounded(text, 0, 1000000, value);
}
