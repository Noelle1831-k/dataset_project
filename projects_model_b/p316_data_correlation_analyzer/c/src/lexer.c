#include "common.h"

static bool lex_is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' ||
           ch == '\f';
}

static bool lex_is_alpha(char ch)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_is_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

static bool lex_is_word(char ch)
{
    return lex_is_alpha(ch) || lex_is_digit(ch) || ch == '_';
}

StatusCode err_set(CliErr *err, const char *code)
{
    if (err != NULL) {
        err->code = code;
    }
    return ST_BAD_ARG;
}

StatusCode lex_split(const char *raw, TokenList *out)
{
    size_t index = 0;
    int count = 0;
    bool overflow = false;

    out->count = 0;
    out->overflow = false;
    while (raw[index] != '\0') {
        size_t length = 0;
        while (raw[index] != '\0' && lex_is_space(raw[index])) {
            index += 1;
        }
        if (raw[index] == '\0') {
            break;
        }
        while (raw[index] != '\0' && !lex_is_space(raw[index])) {
            if (count < TOKEN_CAP && length + 1 < (size_t)TOKEN_LEN) {
                out->items[count][length] = raw[index];
                length += 1;
            } else {
                overflow = true;
            }
            index += 1;
        }
        if (count < TOKEN_CAP) {
            out->items[count][length] = '\0';
            count += 1;
        } else {
            overflow = true;
        }
    }
    out->count = count;
    out->overflow = overflow;
    return ST_OK;
}

int lex_kv_find(const KvList *kv, const char *key)
{
    int index = 0;
    for (index = 0; index < kv->count; index += 1) {
        if (strcmp(kv->keys[index], key) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode lex_decode_kv(const TokenList *list, int start, KvList *out,
                         CliErr *err)
{
    int index = 0;
    int count = 0;

    out->count = 0;
    out->overflow = false;
    for (index = start; index < list->count; index += 1) {
        const char *token = list->items[index];
        size_t pos = 0;
        size_t at = 0;
        int marks = 0;
        size_t length = strlen(token);
        for (pos = 0; pos < length; pos += 1) {
            if (token[pos] == '=') {
                marks += 1;
                at = pos;
            }
        }
        if (marks != 1) {
            return err_set(err, "SYNTAX");
        }
        if (at == 0 || at + 1 >= length) {
            return err_set(err, "SYNTAX");
        }
        if (at >= (size_t)KEY_LEN || length - at >= (size_t)VAL_LEN) {
            return err_set(err, "ARG");
        }
        if (count >= KV_CAP) {
            out->overflow = true;
            continue;
        }
        memcpy(out->keys[count], token, at);
        out->keys[count][at] = '\0';
        memcpy(out->vals[count], token + at + 1, length - at - 1);
        out->vals[count][length - at - 1] = '\0';
        if (lex_kv_find(out, out->keys[count]) >= 0) {
            return err_set(err, "DUP_KEY");
        }
        count += 1;
        out->count = count;
    }
    out->count = count;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw, char *out, CliErr *err)
{
    size_t length = strlen(raw);
    size_t index = 0;

    if (length == 0 || length >= (size_t)ID_LEN) {
        return err_set(err, "ARG");
    }
    for (index = 0; index < length; index += 1) {
        if (!lex_is_word(raw[index])) {
            return err_set(err, "ARG");
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_parse_var(const char *raw, char *out, CliErr *err)
{
    size_t length = strlen(raw);
    size_t index = 0;

    if (length == 0 || length >= (size_t)NAME_LEN) {
        return err_set(err, "ARG");
    }
    if (!lex_is_alpha(raw[0])) {
        return err_set(err, "ARG");
    }
    for (index = 1; index < length; index += 1) {
        if (!lex_is_word(raw[index])) {
            return err_set(err, "ARG");
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_parse_bounded(const char *raw, int64_t low, int64_t high,
                             const char *range_code, int64_t *out, CliErr *err)
{
    size_t length = strlen(raw);
    size_t index = 0;
    size_t start = 0;
    size_t digits = 0;
    bool negative = false;
    int64_t value = 0;

    if (length == 0) {
        return err_set(err, "ARG");
    }
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= length) {
        return err_set(err, "ARG");
    }
    start = index;
    for (; index < length; index += 1) {
        if (!lex_is_digit(raw[index])) {
            return err_set(err, "ARG");
        }
    }
    digits = length - start;
    if (digits > 1 && raw[start] == '0') {
        return err_set(err, "ARG");
    }
    if (digits > 9) {
        return err_set(err, range_code);
    }
    for (index = start; index < length; index += 1) {
        value = value * 10 + (int64_t)(raw[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return err_set(err, range_code);
    }
    *out = value;
    return ST_OK;
}
