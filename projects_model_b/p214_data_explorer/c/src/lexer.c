#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

int lex_split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool lex_parse_int(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    size_t length = strlen(text);
    if (start >= length || length - start > 10) {
        return false;
    }
    int64_t parsed = 0;
    for (size_t i = start; i < length; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        parsed = parsed * 10 + (int64_t)(text[i] - '0');
    }
    if (start == 1) {
        parsed = -parsed;
    }
    if (parsed < MIN_VALUE || parsed > MAX_VALUE) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_digits_only(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool lex_valid_id(const char *text, size_t limit) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > limit) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_name(const char *text) {
    return lex_valid_id(text, MAX_NAME);
}

int64_t lex_trunc_div(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) {
        return 0;
    }
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}
