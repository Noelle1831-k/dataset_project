#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

StatusCode lex_parse_int(const char *token, int low, int high, int *out) {
    const char *cursor = token;
    if (*cursor == '-') {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_SYNTAX;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_SYNTAX;
        }
        cursor++;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token, &end, 10);
    if (end == token || *end != '\0') {
        return ST_SYNTAX;
    }
    if (errno == ERANGE || value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = (int)value;
    return ST_OK;
}

bool lex_valid_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length >= ID_SIZE || !(token[0] >= 'a' && token[0] <= 'z')) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char character = token[index];
        bool lower = character >= 'a' && character <= 'z';
        bool digit = character >= '0' && character <= '9';
        if (!lower && !digit && character != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_quality(const char *token) {
    return dom_quality_index(token) >= 0;
}

bool lex_arity(int count, int expected) {
    return count == expected;
}
