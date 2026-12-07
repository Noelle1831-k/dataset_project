#include "common.h"

int lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens,
              int *count) {
    const char *cursor = line;
    int total = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (total >= max_tokens) {
            return 0;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= LEX_TOKEN_MAX - 1) {
                return 0;
            }
            tokens[total][length] = *cursor;
            length++;
            cursor++;
        }
        tokens[total][length] = '\0';
        total++;
    }
    *count = total;
    return 1;
}

int lex_parse_pairs(char tokens[][LEX_TOKEN_MAX], int count, Pairs *pairs) {
    pairs->count = 0;
    if (count > MAX_PAIRS) {
        return 0;
    }
    for (int index = 0; index < count; index++) {
        char *equal = strchr(tokens[index], '=');
        if (equal == NULL || equal == tokens[index] || equal[1] == '\0') {
            return 0;
        }
        size_t key_length = (size_t)(equal - tokens[index]);
        size_t value_length = strlen(equal + 1);
        if (key_length >= PAIR_KEY_MAX || value_length >= PAIR_VALUE_MAX) {
            return 0;
        }
        for (int prior = 0; prior < pairs->count; prior++) {
            if (strlen(pairs->items[prior].key) == key_length &&
                memcmp(pairs->items[prior].key, tokens[index], key_length) == 0) {
                return 0;
            }
        }
        Pair *pair = &pairs->items[pairs->count];
        memcpy(pair->key, tokens[index], key_length);
        pair->key[key_length] = '\0';
        memcpy(pair->value, equal + 1, value_length + 1);
        pairs->count++;
    }
    return 1;
}

int lex_pair_has(const Pairs *pairs, const char *key) {
    return lex_pair_get(pairs, key) != NULL;
}

const char *lex_pair_get(const Pairs *pairs, const char *key) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

int lex_parse_uint(const char *text, int64_t *value) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return 0;
    }
    int64_t total = 0;
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ch - '0');
        if (total > MAX_NUMBER) {
            return 0;
        }
    }
    *value = total;
    return 1;
}

int lex_valid_token(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) {
            return 0;
        }
    }
    return 1;
}
