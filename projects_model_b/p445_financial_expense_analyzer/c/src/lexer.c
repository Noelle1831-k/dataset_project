#include "common.h"

static bool lex_ascii_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
           || (ch >= '0' && ch <= '9');
}

int lex_tokenize(const char *line, Token *tokens, int capacity) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (count >= capacity) {
            return capacity + 1;
        }
        Token *token = &tokens[count];
        size_t length = pos - start;
        token->truncated = length >= TOKEN_TEXT_MAX;
        if (token->truncated) {
            length = TOKEN_TEXT_MAX - 1;
        }
        memcpy(token->text, line + start, length);
        token->text[length] = '\0';
        token->index = count;
        count += 1;
    }
    return count;
}

StatusCode lex_decode_int(const Token *token, int64_t low, int64_t high,
                          const char *range_error, int64_t *value,
                          const char **error) {
    const char *text = token->text;
    size_t start = 0;
    if (token->truncated) {
        *error = range_error;
        return ST_BAD_ARG;
    }
    if (text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        *error = "ERR BAD_AMOUNT";
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    bool overflow = false;
    for (size_t i = start; text[i] != '\0'; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            *error = "ERR BAD_AMOUNT";
            return ST_BAD_ARG;
        }
        int digit = text[i] - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            overflow = true;
        } else if (!overflow) {
            parsed = parsed * 10 + digit;
        }
    }
    if (overflow) {
        *error = range_error;
        return ST_BAD_ARG;
    }
    int64_t signed_value = (start == 1) ? -parsed : parsed;
    if (signed_value < low || signed_value > high) {
        *error = range_error;
        return ST_BAD_ARG;
    }
    *value = signed_value;
    return ST_OK;
}

StatusCode lex_decode_positive(const Token *token, int64_t high,
                               const char *range_error, int64_t *value,
                               const char **error) {
    return lex_decode_int(token, 0, high, range_error, value, error);
}

bool lex_valid_id(const Token *token) {
    size_t length = strlen(token->text);
    if (token->truncated || length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = token->text[i];
        if (!lex_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_category(const Token *token) {
    size_t length = strlen(token->text);
    if (token->truncated || length < 1 || length > 16) {
        return false;
    }
    if (token->text[0] < 'a' || token->text[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = token->text[i];
        if ((ch < 'a' || ch > 'z') && !lex_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
