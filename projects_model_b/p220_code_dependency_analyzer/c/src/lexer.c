#include "common.h"

StatusCode lex_split(const char *raw, TokenList *list)
{
    size_t len = strlen(raw);
    if (len >= TOKEN_BUF) {
        return ST_BAD_ARG;
    }
    memcpy(list->buf, raw, len + 1);
    list->n = 0;
    size_t at = 0;
    while (at < len) {
        while (at < len && isspace((unsigned char)list->buf[at])) {
            list->buf[at] = '\0';
            at += 1;
        }
        if (at >= len) {
            break;
        }
        if (list->n >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        list->tok[list->n] = &list->buf[at];
        list->n += 1;
        while (at < len && !isspace((unsigned char)list->buf[at])) {
            at += 1;
        }
        if (at < len) {
            list->buf[at] = '\0';
            at += 1;
        }
    }
    return ST_OK;
}

bool lex_is_alpha(char c)
{
    return isalpha((unsigned char)c) != 0;
}

StatusCode lex_canonical(TokenList *list)
{
    if (list->n < 1) {
        return ST_BAD_ARG;
    }
    const char *tok = list->tok[0];
    size_t len = strlen(tok);
    if (len < 1 || len >= sizeof(list->cmd)) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; i += 1) {
        if (!lex_is_alpha(tok[i])) {
            return ST_BAD_ARG;
        }
        list->cmd[i] = (char)toupper((unsigned char)tok[i]);
    }
    list->cmd[len] = '\0';
    return ST_OK;
}

static bool run_digits(const char *tok, size_t from, size_t to)
{
    if (to <= from || to - from > 7) {
        return false;
    }
    for (size_t i = from; i < to; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

StatusCode lex_decode_module(const TokenList *list, int index, const char **out)
{
    if (index < 0 || index >= list->n) {
        return ST_BAD_ARG;
    }
    const char *tok = list->tok[index];
    size_t len = strlen(tok);
    if (len < 1 || len > 32) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = tok[i];
        bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '.' || c == ':' ||
                  c == '-';
        if (!ok) {
            return ST_BAD_ARG;
        }
    }
    *out = tok;
    return ST_OK;
}

static StatusCode decode_bounded(const TokenList *list, int index, int64_t lo,
                                 int64_t hi, int64_t *out)
{
    if (index < 0 || index >= list->n) {
        return ST_BAD_ARG;
    }
    const char *tok = list->tok[index];
    size_t len = strlen(tok);
    size_t from = 0;
    if (len > 0 && (tok[0] == '+' || tok[0] == '-')) {
        from = 1;
    }
    if (!run_digits(tok, from, len)) {
        return ST_BAD_ARG;
    }
    int64_t value = strtoll(tok, NULL, 10);
    if (value < lo || value > hi) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_count(const TokenList *list, int index, int64_t lo, int64_t hi,
                            int64_t *out)
{
    if (index < 0 || index >= list->n) {
        return ST_BAD_ARG;
    }
    const char *tok = list->tok[index];
    if (!run_digits(tok, 0, strlen(tok))) {
        return ST_BAD_ARG;
    }
    return decode_bounded(list, index, lo, hi, out);
}

StatusCode lex_decode_signed(const TokenList *list, int index, int64_t lo, int64_t hi,
                             int64_t *out)
{
    return decode_bounded(list, index, lo, hi, out);
}

StatusCode lex_decode_optional(const TokenList *list, int index, int64_t fallback,
                               int64_t lo, int64_t hi, int64_t *out)
{
    if (index < 0 || index >= list->n) {
        *out = fallback;
        return ST_OK;
    }
    return lex_decode_count(list, index, lo, hi, out);
}

StatusCode lex_expect_arity(const TokenList *list, int exact)
{
    return list->n == exact ? ST_OK : ST_BAD_ARG;
}

StatusCode lex_expect_range(const TokenList *list, int lo, int hi)
{
    return (list->n >= lo && list->n <= hi) ? ST_OK : ST_BAD_ARG;
}
