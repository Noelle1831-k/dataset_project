#include "common.h"

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static bool lex_is_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

int lex_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_is_space(*cursor)) {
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

void lex_upper(char *text) {
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
        index += 1;
    }
}

bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    size_t digits = length - start;
    if (digits == 0 || digits > 18) {
        return false;
    }
    int64_t value = 0;
    size_t index = start;
    while (index < length) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(token[index] - '0');
        index += 1;
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_id(const char *token, char *out) {
    size_t length = strlen(token);
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        if (!lex_is_alnum(token[index]) && token[index] != '_') {
            return false;
        }
        index += 1;
    }
    index = 0;
    while (index < length) {
        char ch = token[index];
        out[index] = (ch >= 'A' && ch <= 'Z') ? (char)(ch - 'A' + 'a') : ch;
        index += 1;
    }
    out[length] = '\0';
    return true;
}

int lex_parse_kind(const char *token) {
    char upper[TOKEN_MAX];
    size_t length = strlen(token);
    if (length >= TOKEN_MAX) {
        return FILT_NONE;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        upper[index] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
        index += 1;
    }
    upper[length] = '\0';
    if (strcmp(upper, "BLUR") == 0) {
        return FILT_BLUR;
    }
    if (strcmp(upper, "SHARPEN") == 0) {
        return FILT_SHARPEN;
    }
    if (strcmp(upper, "POSTERIZE") == 0) {
        return FILT_POSTERIZE;
    }
    if (strcmp(upper, "GRAIN") == 0) {
        return FILT_GRAIN;
    }
    if (strcmp(upper, "EDGE") == 0) {
        return FILT_EDGE;
    }
    return FILT_NONE;
}
