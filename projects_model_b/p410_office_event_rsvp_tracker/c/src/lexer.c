#include "common.h"

int lex_tokenize(char *line, Tokens *tokens) {
    tokens->n = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->n == MAX_TOKENS) {
            return 0;
        }
        tokens->items[tokens->n++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return 1;
}

int lex_parse_pairs(const Tokens *tokens, Pairs *pairs) {
    pairs->n = 0;
    for (int index = 1; index < tokens->n; index++) {
        char *token = tokens->items[index];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || *(equals + 1) == '\0') {
            return 0;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= sizeof(pairs->items[0].key) ||
            strlen(value) >= sizeof(pairs->items[0].value)) {
            return 0;
        }
        for (int prior = 0; prior < pairs->n; prior++) {
            if (strcmp(pairs->items[prior].key, key) == 0) {
                return 0;
            }
        }
        Pair *pair = &pairs->items[pairs->n++];
        snprintf(pair->key, sizeof(pair->key), "%s", key);
        snprintf(pair->value, sizeof(pair->value), "%s", value);
    }
    return 1;
}

int lex_parse_int(const char *text, int64_t lower, int64_t upper, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        if (value > 1000000000000LL) {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    if (value < lower || value > upper) {
        return 0;
    }
    *out = value;
    return 1;
}

bool lex_valid_id(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > MAX_ID) {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_status(const char *text) {
    return strcmp(text, "yes") == 0 || strcmp(text, "no") == 0 ||
           strcmp(text, "wait") == 0;
}

bool lex_require_keys(const Pairs *pairs, const char *const *keys, int count) {
    if (pairs->n != count) {
        return false;
    }
    for (int index = 0; index < count; index++) {
        bool found = false;
        for (int other = 0; other < pairs->n; other++) {
            if (strcmp(pairs->items[other].key, keys[index]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

const char *lex_value(const Pairs *pairs, const char *key) {
    for (int index = 0; index < pairs->n; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}
