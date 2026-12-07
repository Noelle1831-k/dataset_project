#include "common.h"

int lex_tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0' || count >= max_tokens) break;
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_MAX - 1) tokens[count][length++] = *cursor;
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int lex_integer(const char *token, int64_t *value) {
    if (token == NULL || *token == '\0') return 0;
    const char *cursor = token;
    int negative = 0;
    if (*cursor == '-') { negative = 1; cursor++; }
    if (*cursor == '\0') return 0;
    int64_t parsed = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) return 0;
        parsed = parsed * 10 + (*cursor - '0');
        if (parsed > 1000000000LL) return 0;
        cursor++;
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

int lex_bounded(const char *token, int64_t low, int64_t high, int64_t *value, char error[8]) {
    if (!lex_integer(token, value)) {
        strcpy(error, "SYNTAX");
        return 0;
    }
    if (*value < low || *value > high) {
        strcpy(error, "RANGE");
        return 0;
    }
    return 1;
}

int lex_identifier(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 32) return 0;
    for (size_t index = 0; index < length; index++) {
        char character = token[index];
        if (!(isalnum((unsigned char)character) || character == '_' || character == '-')) return 0;
    }
    return 1;
}

int lex_assignment(const char *token, char key[16], char value[TOKEN_MAX]) {
    const char *marker = strchr(token, '=');
    if (marker == NULL || marker == token) return 0;
    size_t key_length = (size_t)(marker - token);
    size_t value_length = strlen(marker + 1);
    if (key_length >= 16 || value_length == 0 || value_length >= TOKEN_MAX) return 0;
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    strcpy(value, marker + 1);
    return 1;
}
