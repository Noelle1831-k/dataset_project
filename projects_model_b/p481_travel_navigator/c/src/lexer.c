#include "common.h"

const char *err_text(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "ERR ARG";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    case ST_DUPLICATE: return "ERR DUPLICATE";
    case ST_BAD_MODE: return "ERR MODE";
    case ST_BOUNDS: return "ERR BOUNDS";
    case ST_FIELD: return "ERR FIELD";
    case ST_VERSION: return "ERR VERSION";
    case ST_NO_ROUTE: return "ERR NO_ROUTE";
    case ST_SYNTAX: return "ERR SYNTAX";
    default: return "ERR INTERNAL";
    }
}

int lex_tokenize(const char *line, TokenVec *tokens) {
    size_t index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t start = index;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index == start) {
            continue;
        }
        size_t length = index - start;
        if (length >= MAX_TOKEN || tokens->count >= MAX_PAIRS) {
            return -1;
        }
        memcpy(tokens->items[tokens->count], line + start, length);
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return tokens->count;
}

bool lex_parse_pairs(const TokenVec *tokens, PairMap *pairs) {
    pairs->count = 0;
    for (int index = 0; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0') {
            return false;
        }
        size_t key_length = (size_t)(split - token);
        size_t value_length = strlen(split + 1);
        if (key_length == 0 || key_length >= sizeof(pairs->items[0].key) ||
            value_length >= MAX_TOKEN || pairs->count >= MAX_PAIRS) {
            return false;
        }
        Pair *slot = &pairs->items[pairs->count];
        memcpy(slot->key, token, key_length);
        slot->key[key_length] = '\0';
        memcpy(slot->value, split + 1, value_length + 1);
        for (int prior = 0; prior < pairs->count; ++prior) {
            if (strcmp(pairs->items[prior].key, slot->key) == 0) {
                return false;
            }
        }
        pairs->count += 1;
    }
    return true;
}

const char *pair_get(const PairMap *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

bool pair_has(const PairMap *pairs, const char *key) {
    return pair_get(pairs, key) != NULL;
}

bool lex_parse_uint(const char *text, int64_t low, int64_t high,
                    int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (size_t index = 0; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (!isdigit((unsigned char)ch)) {
            return false;
        }
        int digit = ch - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_NAME) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

void lex_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}
