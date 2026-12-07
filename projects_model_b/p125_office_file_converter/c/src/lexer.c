#include "common.h"

const char *status_text(StatusCode code) {
    switch (code) {
    case ST_OK: return "";
    case ST_BAD_SYNTAX: return "BAD_SYNTAX";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_BAD_ID: return "BAD_ID";
    case ST_BAD_KIND: return "BAD_KIND";
    case ST_BAD_FORMAT: return "BAD_FORMAT";
    case ST_BAD_VALUE: return "BAD_VALUE";
    case ST_BAD_FIELD: return "BAD_FIELD";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    }
    return "BAD_ARG";
}

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    while (*line != '\0') {
        while (*line != '\0' && isspace((unsigned char)*line)) line++;
        if (*line == '\0') break;
        int length = 0;
        while (*line != '\0' && !isspace((unsigned char)*line)) {
            if (count < max_tokens && length < TOKEN_LEN - 1) {
                tokens[count][length++] = *line;
            }
            line++;
        }
        if (count < max_tokens) {
            tokens[count][length] = '\0';
            count++;
        }
    }
    return count;
}

int lex_int(const char *token, int64_t low, int64_t high, int64_t *value) {
    if (token == NULL || *token == '\0' || strlen(token) > 9) return 0;
    if (token[0] == '0' && token[1] != '\0') return 0;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (!isdigit((unsigned char)*cursor)) return 0;
    }
    long long parsed = strtoll(token, NULL, 10);
    if (parsed < low || parsed > high) return 0;
    *value = (int64_t)parsed;
    return 1;
}

int lex_id(const char *token, char *value) {
    if (token == NULL) return 0;
    size_t length = strlen(token);
    if (length < 1 || length > 24) return 0;
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) return 0;
    }
    strcpy(value, token);
    return 1;
}

int lex_word(const char *token, const char *const *allowed, int count, char *value) {
    if (token == NULL) return 0;
    size_t length = strlen(token);
    if (length >= TOKEN_LEN) return 0;
    for (size_t index = 0; index <= length; index++) value[index] = (char)tolower((unsigned char)token[index]);
    for (int index = 0; index < count; index++) {
        if (strcmp(value, allowed[index]) == 0) return 1;
    }
    return 0;
}

int lex_split(const char *token, char *key, char *value) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) return 0;
    size_t length = (size_t)(equals - token);
    if (length >= TOKEN_LEN) return 0;
    for (size_t index = 0; index < length; index++) key[index] = (char)tolower((unsigned char)token[index]);
    key[length] = '\0';
    strcpy(value, equals + 1);
    return 1;
}
