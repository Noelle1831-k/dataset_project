#include "common.h"

void lex_split(const char *line, TokenList *tokens) {
    size_t used = 0;
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        used = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (used < LEX_MAX_TOKEN) {
                tokens->items[tokens->count][used] = *cursor;
                ++used;
            }
            ++cursor;
        }
        tokens->items[tokens->count][used] = '\0';
        if (tokens->count + 1 < LEX_MAX_TOKENS) {
            ++tokens->count;
        } else {
            break;
        }
    }
}

bool lex_is_ident(const char *token) {
    size_t index;
    size_t length;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length == 0 || length > LEX_MAX_ID) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        const char ch = token[index];
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_integer(const char *token, int64_t *out, ErrorCode *err) {
    size_t index = 0;
    bool negative = false;
    uint64_t accumulator = 0;
    uint64_t limit;
    size_t length;
    if (token == NULL || out == NULL) {
        return err_fail(err, "BAD_NUMBER");
    }
    length = strlen(token);
    if (length == 0 || length > 19) {
        return err_fail(err, "BAD_NUMBER");
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index == length) {
        return err_fail(err, "BAD_NUMBER");
    }
    limit = negative ? (uint64_t)INT64_MAX + 1u : (uint64_t)INT64_MAX;
    for (; index < length; ++index) {
        uint64_t digit;
        if (token[index] < '0' || token[index] > '9') {
            return err_fail(err, "BAD_NUMBER");
        }
        digit = (uint64_t)(token[index] - '0');
        if (accumulator > (limit - digit) / 10u) {
            return err_fail(err, "BAD_NUMBER");
        }
        accumulator = accumulator * 10u + digit;
    }
    if (negative) {
        if (accumulator == (uint64_t)INT64_MAX + 1u) {
            *out = INT64_MIN;
        } else {
            *out = -(int64_t)accumulator;
        }
    } else {
        *out = (int64_t)accumulator;
    }
    return true;
}
