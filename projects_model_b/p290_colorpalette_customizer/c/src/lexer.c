#include "common.h"

static bool copy_part(char *dest, size_t cap, const char *source, size_t length) {
    if (length == 0 || length >= cap) {
        return false;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
    return true;
}

StatusCode lex_line(const char *line, Lexed *out) {
    size_t index = 0;
    size_t length = strlen(line);
    out->ntokens = 0;
    out->command[0] = '\0';
    if (length > MAX_LINE) {
        return ST_RANGE;
    }
    while (index < length && isspace((unsigned char)line[index])) {
        ++index;
    }
    if (index == length) {
        return ST_OK;
    }
    const size_t start = index;
    while (index < length && !isspace((unsigned char)line[index])) {
        ++index;
    }
    if (!copy_part(out->command, sizeof(out->command), line + start, index - start)) {
        return ST_SYNTAX;
    }
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (index == length) {
            break;
        }
        if (out->ntokens >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        const size_t word_start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            ++index;
        }
        const char *equals = (const char *)memchr(
            line + word_start, '=', index - word_start);
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        const size_t at = (size_t)(equals - line);
        if (at == word_start || at + 1 >= index) {
            return ST_SYNTAX;
        }
        if (memchr(line + at + 1, '=', index - at - 1) != NULL) {
            return ST_SYNTAX;
        }
        Token *token = &out->tokens[out->ntokens];
        if (!copy_part(token->key, sizeof(token->key), line + word_start, at - word_start)) {
            return ST_SYNTAX;
        }
        if (!copy_part(token->value, sizeof(token->value), line + at + 1, index - at - 1)) {
            return ST_SYNTAX;
        }
        ++out->ntokens;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t *out) {
    const size_t length = strlen(text);
    size_t start = 0;
    if (length == 0 || (length == 1 && text[0] == '-')) {
        return ST_BAD_ARG;
    }
    if (text[0] == '-') {
        start = 1;
    }
    for (size_t index = start; index < length; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    const long long value = strtoll(text, NULL, 10);
    if (errno == ERANGE) {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_range(const char *text, int low, int high, int *out) {
    int64_t value = 0;
    StatusCode status = lex_parse_int(text, &value);
    if (status != ST_OK) {
        return status;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode lex_args(const Lexed *lexed, const char *const *allowed, int nallowed, Args *out) {
    out->count = 0;
    for (int index = 0; index < lexed->ntokens; ++index) {
        const Token *token = &lexed->tokens[index];
        bool known = false;
        for (int check = 0; check < nallowed; ++check) {
            if (strcmp(token->key, allowed[check]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
        for (int check = 0; check < out->count; ++check) {
            if (strcmp(token->key, out->items[check].key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->items[out->count].key = token->key;
        out->items[out->count].value = token->value;
        ++out->count;
    }
    return ST_OK;
}

const char *args_get(const Args *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

StatusCode args_require(const Args *args, const char *const *keys, int nkeys) {
    for (int index = 0; index < nkeys; ++index) {
        if (args_get(args, keys[index]) == NULL) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
