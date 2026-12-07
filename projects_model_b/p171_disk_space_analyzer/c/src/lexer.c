#include "common.h"

int lex_tokenize(char *line, char **tokens, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= cap) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int lex_size(const char *token, int64_t *value) {
    int64_t candidate = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    for (int i = 0; token[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)token[i])) {
            return 0;
        }
        int64_t digit = (int64_t)(token[i] - '0');
        if (candidate > (MAX_SIZE - digit) / 10) {
            return 0;
        }
        candidate = candidate * 10 + digit;
    }
    *value = candidate;
    return 1;
}

int lex_kind(const char *token, char *kind, int cap) {
    if (token == NULL || cap < 5) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length >= (size_t)cap) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        kind[i] = (char)toupper((unsigned char)token[i]);
    }
    kind[length] = '\0';
    return strcmp(kind, "FILE") == 0 || strcmp(kind, "DIR") == 0;
}

int lex_path(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 120) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (token[i] < 33 || token[i] > 126) {
            return 0;
        }
    }
    return 1;
}
