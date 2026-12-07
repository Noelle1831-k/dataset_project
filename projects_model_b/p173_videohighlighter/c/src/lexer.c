#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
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
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

StatusCode lex_parse_int(const char *token, int64_t *value) {
    if (token == NULL || token[0] == '\0') {
        return ST_TYPE_ERROR;
    }
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_TYPE_ERROR;
    }
    int64_t magnitude = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return ST_TYPE_ERROR;
        }
        int digit = *cursor - '0';
        if (magnitude > (MAX_ABS - digit) / 10) {
            return ST_RANGE_ERROR;
        }
        magnitude = magnitude * 10 + digit;
        cursor += 1;
    }
    *value = negative ? -magnitude : magnitude;
    return ST_OK;
}

bool lex_valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    size_t index = 0;
    for (; index < length; index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_exact_arity(int count, int expected) {
    return count == expected;
}

bool lex_arity_between(int count, int low, int high) {
    return count >= low && count <= high;
}
