#include "common.h"

const char *lex_code_name(LexCode code) {
    switch (code) {
        case LEX_OK:
            return "OK";
        case LEX_SYNTAX:
            return "SYNTAX";
        case LEX_RANGE:
            return "RANGE";
        case LEX_ARG:
            return "ARG";
    }
    return "SYNTAX";
}

int lex_split(const char *line, char (*tokens)[TOKEN_MAX], int max_tokens) {
    int count = 0;
    int length = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (length > 0) {
                tokens[count][length] = '\0';
                count += 1;
                length = 0;
                if (count >= max_tokens) {
                    return count;
                }
            }
        } else if (length < TOKEN_MAX - 1) {
            tokens[count][length] = ch;
            length += 1;
        }
        i += 1;
    }
    if (length > 0 && count < max_tokens) {
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool lex_is_name(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > NAME_MAX_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = token[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

LexCode lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    if (token == NULL || token[0] == '\0') {
        return LEX_SYNTAX;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    const char *body = token + start;
    if (*body == '\0') {
        return LEX_SYNTAX;
    }
    if (strlen(body) > 18) {
        return LEX_RANGE;
    }
    int64_t value = 0;
    for (const char *cursor = body; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return LEX_SYNTAX;
        }
        value = value * 10 + (int64_t)(*cursor - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return LEX_RANGE;
    }
    *out = value;
    return LEX_OK;
}

void lex_upper_copy(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0' && i < TOKEN_MAX - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 'a' + 'A');
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

bool lex_decode_command(const char *token, char *out) {
    lex_upper_copy(token, out);
    if (out[0] == '\0') {
        return false;
    }
    for (int i = 0; out[i] != '\0'; ++i) {
        char ch = out[i];
        if ((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}
