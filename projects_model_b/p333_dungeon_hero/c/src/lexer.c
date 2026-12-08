#include "common.h"

int lex_tokenize(const char *line, TokenList *tokens) {
    size_t length = strlen(line);
    size_t index = 0;
    tokens->count = 0;
    if (length > 512) {
        return 0;
    }
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t width = index - start;
        if (tokens->count >= MAX_TOKENS || width >= MAX_TOKEN) {
            return 0;
        }
        memcpy(tokens->items[tokens->count], line + start, width);
        tokens->items[tokens->count][width] = '\0';
        tokens->count += 1;
    }
    return tokens->count > 0;
}

int lex_split_pair(const char *token, char *key, char *value) {
    const char *at = strchr(token, '=');
    if (at == NULL) {
        return 0;
    }
    size_t key_len = (size_t)(at - token);
    const char *tail = at + 1;
    if (key_len == 0 || key_len >= KEY_CAP || *tail == '\0'
        || strlen(tail) >= VALUE_CAP || strchr(tail, '=') != NULL) {
        return 0;
    }
    for (size_t i = 0; i < key_len; i += 1) {
        key[i] = (char)tolower((unsigned char)token[i]);
    }
    key[key_len] = '\0';
    memcpy(value, tail, strlen(tail) + 1);
    return 1;
}

const char *lex_get(const PairMap *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i += 1) {
        if (strcmp(pairs->keys[i], key) == 0) {
            return pairs->values[i];
        }
    }
    return NULL;
}

int lex_unpack(const TokenList *tokens, int start, const char *const *allowed,
               int nallowed, const char *const *required, int nrequired,
               PairMap *pairs) {
    pairs->count = 0;
    if (start > tokens->count || tokens->count - start > nallowed) {
        return 0;
    }
    for (int i = start; i < tokens->count; i += 1) {
        char key[KEY_CAP];
        char value[VALUE_CAP];
        if (!lex_split_pair(tokens->items[i], key, value)) {
            return 0;
        }
        int allowed_key = 0;
        for (int j = 0; j < nallowed; j += 1) {
            if (strcmp(key, allowed[j]) == 0) {
                allowed_key = 1;
            }
        }
        if (!allowed_key || lex_get(pairs, key) != NULL) {
            return 0;
        }
        memcpy(pairs->keys[pairs->count], key, strlen(key) + 1);
        memcpy(pairs->values[pairs->count], value, strlen(value) + 1);
        pairs->count += 1;
    }
    for (int i = 0; i < nrequired; i += 1) {
        if (lex_get(pairs, required[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int lex_to_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return 0;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start >= length) {
        return 0;
    }
    int64_t number = 0;
    for (size_t i = start; i < length; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        number = number * 10 + (text[i] - '0');
    }
    if (text[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *out = number;
    return 1;
}

void lex_normalized(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

int lex_command(const TokenList *tokens, const char *const *commands, int ncommands) {
    char folded[20];
    if (tokens->count == 0 || strlen(tokens->items[0]) >= sizeof(folded)) {
        return -1;
    }
    size_t length = strlen(tokens->items[0]);
    for (size_t i = 0; i < length; i += 1) {
        folded[i] = (char)toupper((unsigned char)tokens->items[0][i]);
    }
    folded[length] = '\0';
    for (int i = 0; i < ncommands; i += 1) {
        if (strcmp(folded, commands[i]) == 0) {
            return i;
        }
    }
    return -1;
}
