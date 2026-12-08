#include "common.h"

void lex_tokenize(const char *line, TokenList *list) {
    const char *cursor = line;
    list->count = 0;
    while (list->count < LEX_MAX_TOKENS && *cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < LEX_TOKEN_LEN - 1) {
                list->items[list->count][length] =
                    (char)toupper((unsigned char)*cursor);
                length += 1;
            }
            cursor += 1;
        }
        list->items[list->count][length] = '\0';
        list->count += 1;
    }
}

StatusCode lex_decode_int(const char *text, i64 *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    i64 value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!isdigit((unsigned char)ch)) {
            return ST_BAD_ARG;
        }
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
        index += 1;
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_require_range(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        return ST_BOUNDS;
    }
    return ST_OK;
}

StatusCode lex_parse_exact(const TokenList *list, int count, i64 low, i64 high,
                           i64 *out) {
    if (list->count != count + 1) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < count; index += 1) {
        StatusCode status = lex_decode_int(list->items[index + 1], &out[index]);
        if (status != ST_OK) {
            return status;
        }
        status = lex_require_range(out[index], low, high);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARGS";
        case ST_BOUNDS: return "ERR BOUNDS";
        case ST_NOT_ADJACENT: return "ERR NOT_ADJACENT";
        case ST_SAME_CELL: return "ERR SAME_CELL";
        case ST_STATE: return "ERR STATE";
        case ST_NO_MATCH: return "ERR NO_MATCH";
        case ST_NO_HISTORY: return "ERR NO_HISTORY";
        case ST_CMD: return "ERR CMD";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
    }
    return "ERR CMD";
}
