#include "common.h"

LexStatus lex_tokenize(const char *line, TokenList *out) {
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
        if (length >= WORD_LEN || out->count >= MAX_WORDS) {
            return LEX_SYNTAX;
        }
        memcpy(out->words[out->count], start, length);
        out->words[out->count][length] = '\0';
        out->count++;
    }
    return out->count == 0 ? LEX_EMPTY : LEX_OK;
}

void lex_uppercase(char *word) {
    for (size_t index = 0; word[index] != '\0'; index++) {
        word[index] = (char)toupper((unsigned char)word[index]);
    }
}

LexStatus lex_bounded_int(const char *token, int64_t low, int64_t high,
                          int64_t *out) {
    const char *body = token;
    if (token[0] == '-') {
        body = token + 1;
    }
    if (*body == '\0') {
        return LEX_SYNTAX;
    }
    size_t length = strlen(body);
    if (length > 9) {
        return LEX_SYNTAX;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isdigit((unsigned char)body[index])) {
            return LEX_SYNTAX;
        }
    }
    int64_t value = strtoll(token, NULL, 10);
    if (value < low || value > high) {
        return LEX_RANGE;
    }
    *out = value;
    return LEX_OK;
}

LexStatus lex_split_pair(const char *token, char *key, char *value) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0') {
        return LEX_SYNTAX;
    }
    size_t key_length = (size_t)(equals - token);
    size_t value_length = strlen(equals + 1);
    if (key_length >= WORD_LEN || value_length >= WORD_LEN) {
        return LEX_SYNTAX;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    for (size_t index = 0; index < key_length; index++) {
        key[index] = (char)tolower((unsigned char)key[index]);
    }
    memcpy(value, equals + 1, value_length);
    value[value_length] = '\0';
    return LEX_OK;
}
