#include "app.h"

char *string_duplicate(const char *text) {
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, length + 1);
    return copy;
}

int string_equals_ci(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        unsigned char a = (unsigned char)*left;
        unsigned char b = (unsigned char)*right;
        if (tolower(a) != tolower(b)) {
            return 0;
        }
        left += 1;
        right += 1;
    }
    return *left == '\0' && *right == '\0';
}

int split_line(const char *line, Tokens *tokens) {
    tokens->items = NULL;
    tokens->count = 0;
    tokens->capacity = 0;
    tokens->buffer = string_duplicate(line);
    if (tokens->buffer == NULL) {
        return -1;
    }
    char *scan = tokens->buffer;
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan == '\0') {
            break;
        }
        char *start = scan;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan != '\0') {
            *scan = '\0';
            scan += 1;
        }
        if (tokens->count == tokens->capacity) {
            int capacity = tokens->capacity == 0 ? 8 : tokens->capacity * 2;
            char **items = (char **)realloc(tokens->items,
                                            sizeof(char *) * (size_t)capacity);
            if (items == NULL) {
                return -1;
            }
            tokens->items = items;
            tokens->capacity = capacity;
        }
        tokens->items[tokens->count] = start;
        tokens->count += 1;
    }
    return 0;
}

void tokens_free(Tokens *tokens) {
    free(tokens->items);
    free(tokens->buffer);
    tokens->items = NULL;
    tokens->buffer = NULL;
    tokens->count = 0;
    tokens->capacity = 0;
}

const char *parse_int(const char *token, long long low, long long high,
                      long long *value) {
    if (token == NULL || token[0] == '\0') {
        return "ERR ARG";
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return "ERR ARG";
    }
    size_t index = start;
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return "ERR ARG";
        }
        index += 1;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0') {
        return "ERR RANGE";
    }
    if (parsed < low || parsed > high) {
        return "ERR RANGE";
    }
    *value = parsed;
    return NULL;
}

int parse_word(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 40) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        if (isspace((unsigned char)token[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

const char *parse_status(const char *token) {
    if (string_equals_ci(token, "all")) {
        return "all";
    }
    if (string_equals_ci(token, "unread")) {
        return "unread";
    }
    if (string_equals_ci(token, "reading")) {
        return "reading";
    }
    if (string_equals_ci(token, "read")) {
        return "read";
    }
    return NULL;
}

const char *parse_field(const char *token) {
    if (string_equals_ci(token, "TITLE")) {
        return "TITLE";
    }
    if (string_equals_ci(token, "GENRE")) {
        return "GENRE";
    }
    if (string_equals_ci(token, "TOTAL")) {
        return "TOTAL";
    }
    if (string_equals_ci(token, "PRIORITY")) {
        return "PRIORITY";
    }
    return NULL;
}
