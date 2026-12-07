#include "common.h"

void lex_copy(char *dst, size_t capacity, const char *src) {
    if (capacity == 0) {
        return;
    }
    size_t n = strlen(src);
    if (n >= capacity) {
        n = capacity - 1;
    }
    memcpy(dst, src, n);
    dst[n] = '\0';
}

int lex_split(const char *line, TokenList *out) {
    out->count = 0;
    const char *at = line;
    while (*at != '\0') {
        while (*at != '\0' && isspace((unsigned char)*at)) {
            at++;
        }
        if (*at == '\0') {
            break;
        }
        size_t length = 0;
        while (*at != '\0' && !isspace((unsigned char)*at)) {
            if (length + 1 >= TOKEN_TEXT) {
                return -1;
            }
            at++;
            length++;
        }
        if (out->count >= MAX_TOKENS) {
            return -1;
        }
        size_t start = (size_t)(at - line) - length;
        if (length >= TOKEN_TEXT) {
            return -1;
        }
        memcpy(out->items[out->count], line + start, length);
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return out->count;
}

bool lex_is_id(const char *text) {
    size_t n = strlen(text);
    if (n < 1 || n > ID_TEXT) {
        return false;
    }
    for (size_t i = 0; i < n; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_kv(const TokenList *tokens, int start, KvMap *out) {
    out->count = 0;
    for (int i = start; i < tokens->count; i++) {
        const char *token = tokens->items[i];
        const char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(eq - token);
        size_t val_len = strlen(eq + 1);
        if (key_len >= sizeof(out->items[0].key) ||
            val_len >= VALUE_TEXT || out->count >= MAX_KV) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < out->count; j++) {
            if (strncmp(out->items[j].key, token, key_len) == 0 &&
                out->items[j].key[key_len] == '\0') {
                return ST_DUP;
            }
        }
        memcpy(out->items[out->count].key, token, key_len);
        out->items[out->count].key[key_len] = '\0';
        lex_copy(out->items[out->count].value, VALUE_TEXT, eq + 1);
        out->count++;
    }
    return ST_OK;
}

const char *lex_get(const KvMap *kv, const char *key) {
    for (int i = 0; i < kv->count; i++) {
        if (strcmp(kv->items[i].key, key) == 0) {
            return kv->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_to_int(const char *text, int64_t low, int64_t high,
                      int64_t *out) {
    size_t n = strlen(text);
    *out = 0;
    if (n == 0 || n > 12) {
        return ST_BAD_ARG;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= n) {
        return ST_BAD_ARG;
    }
    int64_t total = 0;
    for (size_t i = start; i < n; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return ST_BAD_ARG;
        }
        total = total * 10 + (text[i] - '0');
    }
    if (text[0] == '-') {
        total = -total;
    }
    if (total < low || total > high) {
        return ST_BAD_ARG;
    }
    *out = total;
    return ST_OK;
}

StatusCode lex_exact_keys(const KvMap *kv, const char *const *keys,
                          int key_count) {
    if (kv->count != key_count) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < key_count; i++) {
        if (lex_get(kv, keys[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_only_keys(const KvMap *kv, const char *const *keys,
                         int key_count) {
    for (int i = 0; i < kv->count; i++) {
        bool found = false;
        for (int j = 0; j < key_count; j++) {
            if (strcmp(kv->items[i].key, keys[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
