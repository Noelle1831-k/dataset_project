#include "common.h"

bool lex_blank(const char *line) {
    while (*line != '\0') {
        if (!isspace((unsigned char)*line)) {
            return false;
        }
        line++;
    }
    return true;
}

StatusCode lex_split(const char *line, LexLine *out, const char **err) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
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
        if (length >= TOKEN_LEN || out->count >= MAX_TOKENS) {
            *err = "ARG";
            return ST_BAD_ARG;
        }
        memcpy(out->items[out->count], start, length);
        out->items[out->count][length] = '\0';
        out->count++;
    }
    if (out->count == 0) {
        *err = "SYNTAX";
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_pairs(const LexLine *line, int start, Pairs *out, const char **err) {
    out->count = 0;
    for (int i = start; i < line->count; i++) {
        char *equals = strchr(line->items[i], '=');
        if (equals == NULL) {
            *err = "SYNTAX";
            return ST_BAD_ARG;
        }
        size_t key_len = (size_t)(equals - line->items[i]);
        size_t value_len = strlen(equals + 1);
        if (key_len == 0 || value_len == 0 || key_len >= sizeof(out->items[0].key) ||
            value_len >= sizeof(out->items[0].value)) {
            *err = "ARG";
            return ST_BAD_ARG;
        }
        for (int j = 0; j < out->count; j++) {
            if (strncmp(out->items[j].key, line->items[i], key_len) == 0 &&
                out->items[j].key[key_len] == '\0') {
                *err = "ARG";
                return ST_BAD_ARG;
            }
        }
        memcpy(out->items[out->count].key, line->items[i], key_len);
        out->items[out->count].key[key_len] = '\0';
        memcpy(out->items[out->count].value, equals + 1, value_len + 1);
        out->count++;
    }
    return ST_OK;
}

const char *lex_get(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_word(const char *raw, char *out, size_t cap, size_t low, size_t high,
                    const char **err) {
    size_t length = strlen(raw);
    if (length < low || length > high || length >= cap) {
        *err = "ARG";
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = raw[i];
        bool good = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!good) {
            *err = "ARG";
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out,
                   const char **err) {
    size_t at = 0;
    if (raw[at] == '+' || raw[at] == '-') {
        at++;
    }
    if (raw[at] == '\0') {
        *err = "TYPE";
        return ST_BAD_ARG;
    }
    for (size_t i = at; raw[i] != '\0'; i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            *err = "TYPE";
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0' || parsed < low || parsed > high) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

void lex_upper(char *text) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

StatusCode lex_check_keys(const Pairs *pairs, const char *const *required, int nreq,
                          const char *const *optional, int nopt, const char **err) {
    for (int i = 0; i < pairs->count; i++) {
        bool allowed = false;
        for (int j = 0; j < nreq; j++) {
            if (strcmp(pairs->items[i].key, required[j]) == 0) allowed = true;
        }
        for (int j = 0; j < nopt; j++) {
            if (strcmp(pairs->items[i].key, optional[j]) == 0) allowed = true;
        }
        if (!allowed) {
            *err = "ARG";
            return ST_BAD_ARG;
        }
    }
    for (int j = 0; j < nreq; j++) {
        if (lex_get(pairs, required[j]) == NULL) {
            *err = "ARG";
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
