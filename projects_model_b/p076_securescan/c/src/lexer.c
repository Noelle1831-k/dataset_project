#include "common.h"

static size_t copy_bounded(char *dst, size_t cap, const char *src, size_t len)
{
    size_t take = len;
    if (take >= cap) {
        take = cap - 1;
    }
    if (take > 0) {
        memcpy(dst, src, take);
    }
    dst[take] = '\0';
    return take;
}

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], int cap)
{
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (pos == start) {
            continue;
        }
        if (count < cap) {
            copy_bounded(tokens[count], LEX_TOKEN_MAX, line + start,
                         pos - start);
            count += 1;
        } else {
            break;
        }
    }
    return count;
}

int lex_valid_id(const char *token)
{
    size_t len = strlen(token);
    if (len < 1 || len > 16) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int lex_valid_target(const char *token)
{
    size_t len = strlen(token);
    if (len < 1 || len > 24) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-' &&
            ch != '.' && ch != '/') {
            return 0;
        }
    }
    return 1;
}

int lex_parse_int(const char *token, int64_t low, int64_t high,
                  int64_t *value)
{
    size_t len = strlen(token);
    if (len < 1 || len > 12) {
        return 0;
    }
    int64_t parsed = 0;
    for (size_t i = 0; i < len; i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        parsed = parsed * 10 + (token[i] - '0');
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int lex_split_kv(const char *token, char *key, size_t key_cap,
                 char *value, size_t value_cap)
{
    const char *cut = strchr(token, '=');
    if (cut == NULL || cut == token || cut[1] == '\0' ||
        strchr(cut + 1, '=') != NULL) {
        return 0;
    }
    copy_bounded(key, key_cap, token, (size_t)(cut - token));
    copy_bounded(value, value_cap, cut + 1, strlen(cut + 1));
    return 1;
}

int lex_split_predicate(const char *token, char *field, size_t field_cap,
                        char *op, size_t op_cap, char *value,
                        size_t value_cap)
{
    static const char *candidates[5] = {">=", "<=", ">", "<", "="};
    size_t cut = (size_t)-1;
    const char *picked = NULL;
    for (int i = 0; i < 5; i += 1) {
        const char *found = strstr(token, candidates[i]);
        if (found != NULL && found != token) {
            size_t index = (size_t)(found - token);
            if (cut == (size_t)-1 || index < cut) {
                cut = index;
                picked = candidates[i];
            }
        }
    }
    if (picked == NULL) {
        return 0;
    }
    const char *raw = token + cut + strlen(picked);
    if (raw[0] == '\0') {
        return 0;
    }
    copy_bounded(field, field_cap, token, cut);
    copy_bounded(op, op_cap, picked, strlen(picked));
    copy_bounded(value, value_cap, raw, strlen(raw));
    return field[0] != '\0';
}
