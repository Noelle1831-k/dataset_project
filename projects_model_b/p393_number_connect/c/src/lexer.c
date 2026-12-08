#include "common.h"

static bool digit_span(const char *body) {
    size_t len;
    if (body == NULL || *body == '\0') {
        return false;
    }
    len = strlen(body);
    if (len > 18) {
        return false;
    }
    while (*body != '\0') {
        if (!isdigit((unsigned char)*body)) {
            return false;
        }
        body++;
    }
    return true;
}

int lex_split(char *line, char **tokens, int max_count) {
    int count = 0;
    char *p = line;
    while (*p != '\0' && count < max_count) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        tokens[count] = p;
        count++;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

bool lex_parse_i64(const char *token, int64_t *out) {
    const char *body = token;
    if (token == NULL || *token == '\0') {
        return false;
    }
    if (*body == '+' || *body == '-') {
        body++;
    }
    if (!digit_span(body)) {
        return false;
    }
    *out = strtoll(token, NULL, 10);
    return true;
}

bool lex_in_bounds(int64_t value, ArgKind kind) {
    switch (kind) {
        case ARG_CAP: return value >= 1 && value <= 4096;
        case ARG_ID: return value >= 1 && value <= 9999;
        case ARG_NUM: return value >= 1 && value <= 999;
        case ARG_POS: return value >= -500 && value <= 500;
        case ARG_UNDO: return value >= 1 && value <= 64;
        case ARG_K: return value >= 1 && value <= 64;
        case ARG_MINLEN: return value >= 1 && value <= 64;
    }
    return false;
}

bool lex_decode(char **tokens, int token_count, const ArgKind *kinds, int kind_count,
                int64_t *out) {
    int index;
    if (token_count != kind_count + 1) {
        return false;
    }
    for (index = 0; index < kind_count; index++) {
        int64_t value = 0;
        if (!lex_parse_i64(tokens[index + 1], &value)) {
            return false;
        }
        if (!lex_in_bounds(value, kinds[index])) {
            return false;
        }
        out[index] = value;
    }
    return true;
}

bool lex_arity(int token_count, int want) {
    return token_count == want;
}

void lex_command(const char *word, char *out, size_t out_size) {
    size_t index = 0;
    if (out_size == 0) {
        return;
    }
    while (word[index] != '\0' && index + 1 < out_size) {
        out[index] = (char)toupper((unsigned char)word[index]);
        index++;
    }
    out[index] = '\0';
}
