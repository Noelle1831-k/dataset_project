#include "common.h"

int lex_split(const char *line, TokenList *out) {
    out->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= LEX_MAX_TOKENS) {
            return -1;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < LEX_TOKEN_MAX) {
                out->items[out->count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        out->items[out->count][length] = '\0';
        out->count += 1;
    }
    return out->count;
}

int lex_command(const TokenList *tokens, char *out, size_t cap) {
    if (tokens->count == 0 || cap == 0) {
        if (cap > 0) {
            out[0] = '\0';
        }
        return 0;
    }
    size_t length = strlen(tokens->items[0]);
    if (length >= cap) {
        length = cap - 1;
    }
    for (size_t i = 0; i < length; ++i) {
        out[i] = (char)toupper((unsigned char)tokens->items[0][i]);
    }
    out[length] = '\0';
    return (int)length;
}

int lex_parse_int(const char *raw, int64_t lo, int64_t hi, const char *name,
                  Decoded *out) {
    out->ok = 0;
    out->value = 0;
    (void)snprintf(out->error, sizeof(out->error), "int %s", name);
    if (raw == NULL || *raw == '\0') {
        return 0;
    }
    int64_t value = 0;
    for (const char *p = raw; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        int64_t digit = (int64_t)(*p - '0');
        if (value > (INT64_MAX - digit) / 10) {
            (void)snprintf(out->error, sizeof(out->error), "range %s", name);
            return 0;
        }
        value = value * 10 + digit;
    }
    if (value < lo || value > hi) {
        (void)snprintf(out->error, sizeof(out->error), "range %s", name);
        return 0;
    }
    out->ok = 1;
    out->value = value;
    out->error[0] = '\0';
    return 1;
}

int lex_parse_word(const char *raw, const char *name, size_t limit,
                   WordResult *out) {
    out->ok = 0;
    out->value[0] = '\0';
    (void)snprintf(out->error, sizeof(out->error), "word %s", name);
    if (raw == NULL || *raw == '\0' || strlen(raw) > limit) {
        return 0;
    }
    for (const char *p = raw; *p != '\0'; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (ch >= 128 || !isalnum(ch)) {
            return 0;
        }
    }
    (void)snprintf(out->value, sizeof(out->value), "%s", raw);
    out->ok = 1;
    out->error[0] = '\0';
    return 1;
}

int lex_parse_pairs(const TokenList *tokens, const char *const *allowed,
                    int allowed_n, PairSet *out) {
    out->ok = 1;
    out->count = 0;
    out->error[0] = '\0';
    for (int i = 1; i < tokens->count; ++i) {
        const char *token = tokens->items[i];
        const char *equal = strchr(token, '=');
        if (equal == NULL) {
            out->ok = 0;
            (void)snprintf(out->error, sizeof(out->error), "syntax token=%s", token);
            return 0;
        }
        size_t key_len = (size_t)(equal - token);
        if (key_len == 0 || key_len >= LEX_KEY_MAX) {
            out->ok = 0;
            (void)snprintf(out->error, sizeof(out->error), "key %s", token);
            return 0;
        }
        char key[LEX_KEY_MAX];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        int matched = 0;
        for (int j = 0; j < allowed_n; ++j) {
            if (strcmp(key, allowed[j]) == 0) {
                matched = 1;
                break;
            }
        }
        if (!matched) {
            out->ok = 0;
            (void)snprintf(out->error, sizeof(out->error), "key %s", key);
            return 0;
        }
        if (out->count >= LEX_MAX_PAIRS) {
            out->ok = 0;
            (void)snprintf(out->error, sizeof(out->error), "argc pairs");
            return 0;
        }
        if (lex_pair_find(out, key) != NULL) {
            out->ok = 0;
            (void)snprintf(out->error, sizeof(out->error), "dup %s", key);
            return 0;
        }
        Pair *pair = &out->items[out->count];
        (void)snprintf(pair->key, sizeof(pair->key), "%s", key);
        (void)snprintf(pair->value, sizeof(pair->value), "%s", equal + 1);
        out->count += 1;
    }
    return out->count;
}

const char *lex_pair_find(const PairSet *set, const char *key) {
    for (int i = 0; i < set->count; ++i) {
        if (strcmp(set->items[i].key, key) == 0) {
            return set->items[i].value;
        }
    }
    return NULL;
}
