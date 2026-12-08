#include "common.h"

static void lex_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

StatusCode lex_tokenize(const char *line, TokenList *tokens) {
    tokens->count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (isspace((unsigned char)line[index])) ++index;
        if (line[index] == '\0') break;
        if (tokens->count >= LEX_MAX_TOKENS) return ST_SYNTAX;
        int length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length >= LEX_MAX_TOKEN - 1) return ST_SYNTAX;
            tokens->items[tokens->count][length++] = line[index++];
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return ST_OK;
}

StatusCode lex_read_command(const TokenList *tokens, char *command, size_t capacity) {
    if (tokens->count == 0 || capacity < LEX_MAX_TOKEN) return ST_SYNTAX;
    snprintf(command, capacity, "%s", tokens->items[0]);
    lex_lower(command);
    for (size_t index = 0; command[index] != '\0'; ++index) {
        if (!isalpha((unsigned char)command[index])) return ST_SYNTAX;
    }
    return ST_OK;
}

const char *lex_pair_get(const PairList *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->keys[index], key) == 0) return pairs->values[index];
    }
    return NULL;
}

bool lex_pair_has(const PairList *pairs, const char *key) {
    return lex_pair_get(pairs, key) != NULL;
}

StatusCode lex_read_pairs(const TokenList *tokens, PairList *pairs) {
    pairs->count = 0;
    for (int index = 1; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_length = (size_t)(equals - token);
        if (key_length == 0 || key_length >= LEX_MAX_KEY || pairs->count >= LEX_MAX_PAIRS) {
            return ST_SYNTAX;
        }
        char key[LEX_MAX_KEY];
        snprintf(key, sizeof(key), "%.*s", (int)key_length, token);
        lex_lower(key);
        for (size_t cursor = 0; cursor < key_length; ++cursor) {
            if (!isalnum((unsigned char)key[cursor]) && key[cursor] != '_') return ST_SYNTAX;
        }
        if (lex_pair_has(pairs, key)) return ST_SYNTAX;
        snprintf(pairs->keys[pairs->count], LEX_MAX_KEY, "%s", key);
        snprintf(pairs->values[pairs->count], LEX_MAX_TOKEN, "%s", equals + 1);
        lex_lower(pairs->values[pairs->count]);
        pairs->count += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 9) return ST_BAD_ARG;
    int64_t number = 0;
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)text[index])) return ST_BAD_ARG;
        number = number * 10 + (int64_t)(text[index] - '0');
    }
    if (number < low || number > high) return ST_BAD_ARG;
    *out = number;
    return ST_OK;
}

StatusCode lex_decode_token(const char *text, size_t maximum, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length == 0 || length > maximum || capacity <= maximum) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        char character = text[index];
        if (!isalnum((unsigned char)character) && character != '_' && character != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, capacity, "%s", text);
    return ST_OK;
}

const char *lex_status_text(StatusCode status) {
    if (status == ST_SYNTAX) return "SYNTAX";
    if (status == ST_BAD_ARG) return "ARG";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_CONFLICT) return "CONFLICT";
    return "ARG";
}
