#include "common.h"

static bool lex_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

static bool lex_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

static bool lex_alnum(char ch)
{
    return lex_digit(ch) || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens)
{
    int count = 0;
    size_t pos = 0;
    size_t length = strlen(line);
    while (pos < length) {
        while (pos < length && lex_space(line[pos])) {
            pos += 1;
        }
        size_t start = pos;
        while (pos < length && !lex_space(line[pos])) {
            pos += 1;
        }
        if (start == pos || count >= max_tokens) {
            continue;
        }
        size_t span = pos - start;
        if (span >= MAX_TOKEN) {
            span = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], line + start, span);
        tokens[count][span] = '\0';
        count += 1;
    }
    return count;
}

bool lex_decode_int(const char *text, int64_t *out)
{
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 13) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; i < length; i += 1) {
        if (!lex_digit(text[i])) {
            return false;
        }
        value = value * 10 + (int64_t)(text[i] - '0');
    }
    *out = negative ? -value : value;
    return true;
}

const char *lex_find(const Args *args, const char *name)
{
    for (int i = 0; i < args->count; i += 1) {
        if (strcmp(args->pairs[i].key, name) == 0) {
            return args->pairs[i].value;
        }
    }
    return NULL;
}

StatusCode lex_pairs(char tokens[][MAX_TOKEN], int count, Args *args)
{
    args->count = 0;
    for (int i = 0; i < count; i += 1) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(equals - tokens[i]);
        size_t value_len = strlen(equals + 1);
        if (key_len >= MAX_TOKEN || value_len >= MAX_TOKEN) {
            return ST_SYNTAX;
        }
        if (args->count >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        for (int j = 0; j < args->count; j += 1) {
            if (strncmp(args->pairs[j].key, tokens[i], key_len) == 0 &&
                strlen(args->pairs[j].key) == key_len) {
                return ST_SYNTAX;
            }
        }
        Pair *pair = &args->pairs[args->count];
        memcpy(pair->key, tokens[i], key_len);
        pair->key[key_len] = '\0';
        memcpy(pair->value, equals + 1, value_len + 1);
        args->count += 1;
    }
    return ST_OK;
}

bool lex_reject_unknown(const Args *args, const char *const *allowed, int allowed_count)
{
    for (int i = 0; i < args->count; i += 1) {
        bool known = false;
        for (int j = 0; j < allowed_count; j += 1) {
            if (strcmp(args->pairs[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

StatusCode lex_read_int(const Args *args, const char *name, int64_t lo, int64_t hi,
                        bool required, int64_t *out, bool *present)
{
    const char *text = lex_find(args, name);
    if (present != NULL) {
        *present = text != NULL;
    }
    if (text == NULL) {
        return required ? ST_BAD_ARG : ST_OK;
    }
    int64_t value = 0;
    if (!lex_decode_int(text, &value) || value < lo || value > hi) {
        return ST_BAD_ARG;
    }
    if (out != NULL) {
        *out = value;
    }
    return ST_OK;
}

StatusCode lex_read_token(const Args *args, const char *name, const char *const *allowed,
                          int allowed_count, bool required, char *out, size_t out_size)
{
    const char *text = lex_find(args, name);
    if (text == NULL) {
        return required ? ST_BAD_ARG : ST_OK;
    }
    for (int i = 0; i < allowed_count; i += 1) {
        if (strcmp(text, allowed[i]) == 0) {
            if (out != NULL && out_size > 0) {
                snprintf(out, out_size, "%s", text);
            }
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

bool lex_valid_id(const char *value)
{
    if (value == NULL) {
        return false;
    }
    size_t length = strlen(value);
    if (length < 1 || length > 24) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!lex_alnum(value[i]) && value[i] != '_') {
            return false;
        }
    }
    return true;
}
