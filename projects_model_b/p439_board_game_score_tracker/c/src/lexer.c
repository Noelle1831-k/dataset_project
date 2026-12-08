#include "common.h"

static bool ascii_ident_char(char c) {
    bool digit = c >= '0' && c <= '9';
    bool lower = c >= 'a' && c <= 'z';
    bool upper = c >= 'A' && c <= 'Z';
    return digit || lower || upper || c == '_' || c == '-';
}

int lex_split(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0' && out->count < MAX_TOKENS) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length >= TOKEN_LEN) {
            length = TOKEN_LEN - 1;
        }
        memcpy(out->tokens[out->count], start, length);
        out->tokens[out->count][length] = '\0';
        out->count++;
    }
    return out->count;
}

void lex_upcase(char *text) {
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        text++;
    }
}

bool lex_arity(const TokenList *tokens, int low, int high, OpError *err) {
    if (tokens->count < low || tokens->count > high) {
        err->code = ST_BAD_ARG;
        err->field = "argc";
        snprintf(err->value, sizeof(err->value), "%d", tokens->count);
        return false;
    }
    return true;
}

bool lex_is_ident(const char *text, size_t max_len) {
    size_t length = strlen(text);
    if (length == 0 || length > max_len) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!ascii_ident_char(text[index])) {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, const char *field,
                    int64_t *out, OpError *err) {
    int64_t sign = 1;
    size_t pos = 0;
    int64_t magnitude = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (text[pos] == '\0') {
        err->code = ST_BAD_ARG;
        err->field = field;
        snprintf(err->value, sizeof(err->value), "%s", text);
        return false;
    }
    for (size_t index = pos; text[index] != '\0'; index++) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            err->code = ST_BAD_ARG;
            err->field = field;
            snprintf(err->value, sizeof(err->value), "%s", text);
            return false;
        }
        if (magnitude > 1000000000LL) {
            err->code = ST_RANGE;
            err->field = field;
            snprintf(err->value, sizeof(err->value), "%s", text);
            return false;
        }
        magnitude = magnitude * 10 + (int64_t)(ch - '0');
    }
    int64_t value = sign * magnitude;
    if (value < low || value > high) {
        err->code = ST_RANGE;
        err->field = field;
        snprintf(err->value, sizeof(err->value), "%s", text);
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_id(const char *text, int64_t *out, OpError *err) {
    return lex_decode_int(text, 1, 999999, "id", out, err);
}

bool lex_decode_delta(const char *text, int64_t *out, OpError *err) {
    return lex_decode_int(text, -500, 500, "delta", out, err);
}

bool lex_decode_limit(const char *text, int64_t low, int64_t high, const char *field,
                      int64_t *out, OpError *err) {
    return lex_decode_int(text, low, high, field, out, err);
}

bool lex_decode_name(const char *text, char *out, OpError *err) {
    if (!lex_is_ident(text, NAME_MAX_LEN)) {
        err->code = ST_BAD_ARG;
        err->field = "name";
        snprintf(err->value, sizeof(err->value), "%s", text);
        return false;
    }
    snprintf(out, NAME_MAX_LEN + 1, "%s", text);
    return true;
}

bool lex_decode_game(const char *text, char *out, OpError *err) {
    if (!lex_is_ident(text, GAME_MAX_LEN)) {
        err->code = ST_BAD_ARG;
        err->field = "game";
        snprintf(err->value, sizeof(err->value), "%s", text);
        return false;
    }
    snprintf(out, GAME_MAX_LEN + 1, "%s", text);
    return true;
}
