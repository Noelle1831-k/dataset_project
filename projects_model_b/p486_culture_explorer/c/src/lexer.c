#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

void lex_canonical(char *token) {
    for (int index = 0; token[index] != '\0'; index += 1) {
        token[index] = (char)toupper((unsigned char)token[index]);
    }
}

bool lex_is_stop(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

bool lex_valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 32) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)token[index]) && token[index] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out) {
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return false;
    }
    for (size_t index = start; token[index] != '\0'; index += 1) {
        if (!isdigit((unsigned char)token[index])) {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    int64_t value = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_arity(char **tokens, int count, int expected) {
    (void)tokens;
    return count == expected;
}

const char *lex_status_text(StatusCode status) {
    if (status == ST_BAD_ARG) return "BAD_ARG";
    if (status == ST_DUP) return "DUP";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_EMPTY) return "EMPTY";
    return "SYNTAX";
}
