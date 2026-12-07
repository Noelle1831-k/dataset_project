#include "common.h"
int lex_tokenize(char *line, TokenVec *tokens) {
    char *token = strtok(line, " \t\r\n");
    tokens->count = 0;
    while (token != NULL) {
        if (tokens->count >= MAX_TOKENS) return ST_RANGE;
        tokens->items[tokens->count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}
int lex_split_pair(char *token, char **key, char **value) {
    char *equals = strchr(token, '=');
    if (equals == NULL || equals == token) return ST_SYNTAX;
    *equals = '\0';
    *key = token;
    *value = equals + 1;
    return ST_OK;
}
static int key_match(const char *token, const char *key) {
    size_t length = strlen(key);
    return strncmp(token, key, length) == 0 && token[length] == '=';
}
const char *lex_value(const TokenVec *tokens, const char *key) {
    for (int i = 1; i < tokens->count; ++i) {
        if (key_match(tokens->items[i], key)) return tokens->items[i] + strlen(key) + 1;
    }
    return NULL;
}
int lex_count_key(const TokenVec *tokens, const char *key) {
    int count = 0;
    for (int i = 1; i < tokens->count; ++i) {
        if (key_match(tokens->items[i], key)) ++count;
    }
    return count;
}
int lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_TYPE;
    size_t at = text[0] == '-' ? 1 : 0;
    if (text[at] == '\0') return ST_TYPE;
    int64_t value = 0;
    bool overflow = false;
    for (; text[at] != '\0'; ++at) {
        if (!isdigit((unsigned char)text[at])) return ST_TYPE;
        if (value < 1000000000000LL) value = value * 10 + (text[at] - '0');
        else overflow = true;
    }
    if (text[0] == '-') value = -value;
    if (overflow || value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}
int lex_id(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length < 1 || length > 12 || length >= cap) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i])) return ST_BAD_ARG;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}
int lex_mode(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length < 1 || length >= cap) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        if (!isalpha((unsigned char)text[i])) return ST_BAD_ARG;
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[length] = '\0';
    return ST_OK;
}
void lex_upper(char *text) {
    for (; *text != '\0'; ++text) *text = (char)toupper((unsigned char)*text);
}
