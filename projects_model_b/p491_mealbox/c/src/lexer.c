#include "common.h"

StatusCode lex_tokenize(const char *line, TokenList *out) {
    size_t length = strlen(line);
    size_t index = 0;
    if (length > 256) {
        return ST_SYNTAX;
    }
    out->count = 0;
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index]) != 0) {
            index++;
        }
        if (index == length) {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        size_t start = index;
        while (index < length && isspace((unsigned char)line[index]) == 0) {
            index++;
        }
        size_t token_length = index - start;
        if (token_length >= TOKEN_LEN) {
            return ST_SYNTAX;
        }
        memcpy(out->tok[out->count], line + start, token_length);
        out->tok[out->count][token_length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_expect(const TokenList *tokens, int count) {
    if (tokens->count != count) {
        return ST_ARG;
    }
    return ST_OK;
}

StatusCode lex_parse_code(const char *raw, char out[CODE_LEN]) {
    size_t length = strlen(raw);
    if (length == 0 || length >= CODE_LEN) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < length; index++) {
        char character = raw[index];
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!upper && !digit) {
            return ST_SYNTAX;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(raw);
    size_t index = 0;
    bool negative = false;
    bool overflow = false;
    int64_t value = 0;
    if (length == 0) {
        return ST_SYNTAX;
    }
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == length) {
        return ST_SYNTAX;
    }
    for (; index < length; index++) {
        char character = raw[index];
        if (character < '0' || character > '9') {
            return ST_SYNTAX;
        }
        if (!overflow) {
            if (value > 100000000000000000LL) {
                overflow = true;
            } else {
                value = value * 10 + (character - '0');
            }
        }
    }
    if (overflow) {
        return ST_RANGE;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_plan(const char *raw, Plan *out) {
    if (strcmp(raw, "BASIC") == 0) {
        *out = PLAN_BASIC;
    } else if (strcmp(raw, "PLUS") == 0) {
        *out = PLAN_PLUS;
    } else if (strcmp(raw, "FAMILY") == 0) {
        *out = PLAN_FAMILY;
    } else {
        return ST_PLAN;
    }
    return ST_OK;
}

StatusCode lex_parse_qty(const char *raw, int64_t *out) {
    return lex_parse_i64(raw, 1, 9, out);
}
