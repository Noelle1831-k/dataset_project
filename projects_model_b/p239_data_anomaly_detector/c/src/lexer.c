#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_LIMIT: return "LIMIT";
        case ST_SYNTAX: return "SYNTAX";
        default: return "SYNTAX";
    }
}

StatusCode lex_split(const char *line, Lexed *out) {
    size_t index = 0;
    bool first = true;
    out->ntok = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) index += 1;
        if (line[index] == '\0') break;
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) index += 1;
        size_t length = index - start;
        if (length == 0 || length >= TOKEN_SIZE) return ST_SYNTAX;
        if (first) {
            if (length > 16) return ST_SYNTAX;
            for (size_t i = 0; i < length; ++i) {
                out->command[i] = (char)toupper((unsigned char)line[start + i]);
            }
            out->command[length] = '\0';
            first = false;
        } else {
            if (out->ntok >= MAX_TOKENS) return ST_SYNTAX;
            memcpy(out->tokens[out->ntok], line + start, length);
            out->tokens[out->ntok][length] = '\0';
            out->ntok += 1;
        }
    }
    if (first) return ST_SYNTAX;
    out->command[16] = '\0';
    return ST_OK;
}

StatusCode lex_parse_pairs(const Lexed *lexed, Pairs *out) {
    out->n = 0;
    for (int i = 0; i < lexed->ntok; ++i) {
        const char *token = lexed->tokens[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return ST_SYNTAX;
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= 24 || value_length >= TOKEN_SIZE || out->n >= 8) return ST_SYNTAX;
        for (int j = 0; j < out->n; ++j) {
            if (strlen(out->keys[j]) == key_length && strncmp(out->keys[j], token, key_length) == 0) {
                return ST_SYNTAX;
            }
        }
        memcpy(out->keys[out->n], token, key_length);
        out->keys[out->n][key_length] = '\0';
        memcpy(out->vals[out->n], equals + 1, value_length + 1);
        out->n += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(raw);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (start == length) return ST_BAD_ARG;
    const char *body = raw + start;
    if (strlen(body) > 1 && body[0] == '0') return ST_BAD_ARG;
    for (size_t i = start; i < length; ++i) {
        if (!isdigit((unsigned char)raw[i])) return ST_BAD_ARG;
    }
    int64_t value = strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *raw) {
    size_t length = strlen(raw);
    if (length < 1 || length > MAX_ID) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)raw[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_decode_name(const char *raw) {
    size_t length = strlen(raw);
    if (length < 1 || length > MAX_NAME) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)raw[i];
        if (!isalnum(ch) && strchr("_-./:", (int)ch) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}

static int pair_index(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->keys[i], key) == 0) return i;
    }
    return -1;
}

StatusCode lex_require_keys(const Pairs *pairs, const char *const *required, int count) {
    if (pairs->n != count) return ST_BAD_ARG;
    for (int i = 0; i < count; ++i) {
        if (pair_index(pairs, required[i]) < 0) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_allow_keys(const Pairs *pairs, const char *const *required, int nreq,
                          const char *const *optional, int nopt) {
    for (int i = 0; i < nreq; ++i) {
        if (pair_index(pairs, required[i]) < 0) return ST_BAD_ARG;
    }
    for (int i = 0; i < pairs->n; ++i) {
        bool found = false;
        for (int j = 0; j < nreq; ++j) found = found || strcmp(pairs->keys[i], required[j]) == 0;
        for (int j = 0; j < nopt; ++j) found = found || strcmp(pairs->keys[i], optional[j]) == 0;
        if (!found) return ST_BAD_ARG;
    }
    return ST_OK;
}
