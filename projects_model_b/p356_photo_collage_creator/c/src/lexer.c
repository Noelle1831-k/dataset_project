#include "common.h"

ErrorCode lex_tokenize(const char *raw, TokenList *tokens) {
    int count = 0;
    const char *cursor = raw;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            return EC_SYNTAX;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_CAP - 1) {
                return EC_SYNTAX;
            }
            tokens->items[count][length++] = *cursor;
            cursor++;
        }
        tokens->items[count][length] = '\0';
        count++;
    }
    tokens->count = count;
    return EC_NONE;
}

ErrorCode lex_command(const char *token) {
    if (*token == '\0') {
        return EC_SYNTAX;
    }
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor < 'A' || *cursor > 'Z') {
            return EC_SYNTAX;
        }
    }
    return EC_NONE;
}

ErrorCode lex_id(const char *token, char *out) {
    size_t length = strlen(token);
    if (length == 0 || length >= ID_CAP) {
        return EC_TYPE;
    }
    for (size_t index = 0; index < length; index++) {
        char character = token[index];
        bool letter = (character >= 'A' && character <= 'Z') ||
                      (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_' && character != '-') {
            return EC_TYPE;
        }
    }
    memcpy(out, token, length + 1);
    return EC_NONE;
}

ErrorCode lex_uint(const char *token, int maximum, int *out) {
    if (*token == '\0') {
        return EC_TYPE;
    }
    i64 value = 0;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return EC_TYPE;
        }
        value = value * 10 + (i64)(*cursor - '0');
        if (value > maximum) {
            return EC_RANGE;
        }
    }
    *out = (int)value;
    return EC_NONE;
}

ErrorCode lex_field(const char *token, char *out) {
    if (*token == '\0') {
        return EC_ARG;
    }
    char first = token[0];
    bool first_letter = (first >= 'A' && first <= 'Z') ||
                        (first >= 'a' && first <= 'z');
    if (!first_letter && first != '_') {
        return EC_ARG;
    }
    size_t length = 0;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        char character = *cursor;
        bool alpha = (character >= 'A' && character <= 'Z') ||
                     (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!alpha && !digit && character != '_') {
            return EC_ARG;
        }
        if (length >= FIELD_CAP - 1) {
            return EC_ARG;
        }
        out[length++] = (char)tolower((unsigned char)character);
    }
    out[length] = '\0';
    return EC_NONE;
}

ErrorCode lex_arity(int actual, int expected) {
    return actual == expected ? EC_NONE : EC_SYNTAX;
}
