#include "common.h"

StatusCode lex_parse_int(const char *text, long long lo, long long hi, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!isdigit((unsigned char)ch)) {
            return ST_BAD_ARG;
        }
        int digit = ch - '0';
        if (value > (INT_LIMIT + 1LL - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_pair(const char *text, long long lo, long long hi, Pos *out) {
    const char *comma = strchr(text, ',');
    if (comma == NULL || strchr(comma + 1, ',') != NULL) {
        return ST_BAD_ARG;
    }
    char first[64];
    char second[64];
    size_t left = (size_t)(comma - text);
    if (left == 0 || left >= sizeof(first) || strlen(comma + 1) >= sizeof(second)) {
        return ST_BAD_ARG;
    }
    memcpy(first, text, left);
    first[left] = '\0';
    strcpy(second, comma + 1);
    long long row = 0;
    long long col = 0;
    if (lex_parse_int(first, lo, hi, &row) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_parse_int(second, lo, hi, &col) != ST_OK) {
        return ST_BAD_ARG;
    }
    out->row = (int)row;
    out->col = (int)col;
    return ST_OK;
}

int lex_tokenize(const char *line, Tokens *tokens) {
    char work[256];
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        length = sizeof(work) - 1;
    }
    memcpy(work, line, length);
    work[length] = '\0';
    tokens->count = 0;
    char *piece = strtok(work, " \t\r\n");
    while (piece != NULL && tokens->count < MAX_TOKENS) {
        if (strlen(piece) >= MAX_TOKEN_LEN) {
            return -1;
        }
        strcpy(tokens->items[tokens->count], piece);
        tokens->count += 1;
        piece = strtok(NULL, " \t\r\n");
    }
    return tokens->count;
}

static int key_allowed(const char *key, const char *const *allowed, int count) {
    for (int i = 0; i < count; ++i) {
        if (strcmp(key, allowed[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *kv_get(const KV *table, const char *key) {
    for (int i = 0; i < table->count; ++i) {
        if (strcmp(table->keys[i], key) == 0) {
            return table->values[i];
        }
    }
    return NULL;
}

int lex_parse_kv(const Tokens *tokens, const char *const *allowed, int allowed_count,
                 const char *const *required, int required_count, KV *out) {
    out->count = 0;
    for (int i = 0; i < tokens->count; ++i) {
        const char *token = tokens->items[i];
        const char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            return 0;
        }
        char key[16];
        size_t key_len = (size_t)(equal - token);
        if (key_len == 0 || key_len >= sizeof(key)) {
            return 0;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        for (size_t j = 0; j < key_len; ++j) {
            key[j] = (char)tolower((unsigned char)key[j]);
        }
        if (!key_allowed(key, allowed, allowed_count) || kv_get(out, key) != NULL) {
            return 0;
        }
        if (strlen(equal + 1) >= MAX_TOKEN_LEN) {
            return 0;
        }
        strcpy(out->keys[out->count], key);
        strcpy(out->values[out->count], equal + 1);
        out->count += 1;
    }
    for (int i = 0; i < required_count; ++i) {
        if (kv_get(out, required[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}
