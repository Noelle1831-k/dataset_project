#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NO_INIT: return "NO_INIT";
        case ST_RANGE: return "RANGE";
        case ST_POLICY: return "POLICY";
        default: return "SYNTAX";
    }
}

StatusCode lex_tokenize(const char *line, Tokens *out) {
    char copy[1024];
    char *token;
    out->n = 0;
    if (strlen(line) >= sizeof(copy)) return ST_SYNTAX;
    strcpy(copy, line);
    for (token = strtok(copy, " \t\r\n"); token != NULL; token = strtok(NULL, " \t\r\n")) {
        if (out->n >= MAX_TOKENS || strlen(token) >= TOKEN_LEN) return ST_SYNTAX;
        strcpy(out->items[out->n++], token);
    }
    return ST_OK;
}

StatusCode lex_slice(const Tokens *src, int start, Tokens *out) {
    int index;
    out->n = 0;
    if (start > src->n) return ST_SYNTAX;
    for (index = start; index < src->n; ++index) {
        strcpy(out->items[out->n++], src->items[index]);
    }
    return ST_OK;
}

StatusCode lex_parse_pairs(const Tokens *tokens, Pairs *out) {
    int index, prior;
    out->n = 0;
    for (index = 0; index < tokens->n; ++index) {
        const char *text = tokens->items[index];
        const char *eq = strchr(text, '=');
        if (eq == NULL || eq == text || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return ST_SYNTAX;
        if (out->n >= MAX_TOKENS || eq - text >= 16 || strlen(eq + 1) >= 48) return ST_SYNTAX;
        for (prior = 0; prior < out->n; ++prior) {
            if (strncmp(out->items[prior].key, text, (size_t)(eq - text)) == 0 &&
                out->items[prior].key[eq - text] == '\0') return ST_SYNTAX;
        }
        strncpy(out->items[out->n].key, text, (size_t)(eq - text));
        out->items[out->n].key[eq - text] = '\0';
        strcpy(out->items[out->n].val, eq + 1);
        ++out->n;
    }
    return ST_OK;
}

const char *lex_value(const Pairs *pairs, const char *key) {
    int index;
    for (index = 0; index < pairs->n; ++index) {
        if (strcmp(pairs->items[index].key, key) == 0) return pairs->items[index].val;
    }
    return NULL;
}

StatusCode lex_only_keys(const Pairs *pairs, const char **allowed, int count) {
    int index, which;
    if (pairs->n != count) return ST_SYNTAX;
    for (index = 0; index < pairs->n; ++index) {
        for (which = 0; which < count; ++which) {
            if (strcmp(pairs->items[index].key, allowed[which]) == 0) break;
        }
        if (which == count) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_parse_i64(const char *text, int64_t *out) {
    int index = 0, negative = 0;
    int64_t number = 0, digit;
    const int64_t limit = 4611686018427387904LL;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') return ST_BAD_ARG;
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') return ST_BAD_ARG;
        digit = text[index] - '0';
        if (number > (limit - digit) / 10) return ST_RANGE;
        number = number * 10 + digit;
    }
    *out = negative ? -number : number;
    return ST_OK;
}

StatusCode lex_bounded(const Pairs *pairs, const char *key, int64_t low, int64_t high, int64_t *out) {
    const char *text = lex_value(pairs, key);
    StatusCode status;
    if (text == NULL) return ST_SYNTAX;
    status = lex_parse_i64(text, out);
    if (status != ST_OK) return status;
    if (*out < low || *out > high) return ST_RANGE;
    return ST_OK;
}

void lex_upper(char *text) {
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        ++text;
    }
}
