#include "common.h"

const char *st_code(StatusCode status) {
    if (status == ST_SYNTAX) {
        return "SYNTAX";
    }
    if (status == ST_DOMAIN) {
        return "DOMAIN";
    }
    if (status == ST_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    if (status == ST_EXISTS) {
        return "EXISTS";
    }
    return "OK";
}

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool lex_require_argc(int count, int expected) {
    return count == expected;
}

StatusCode lex_int(const char *token, int64_t *value) {
    if (token == NULL || token[0] == '\0') {
        return ST_SYNTAX;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return ST_SYNTAX;
    }
    int64_t parsed = 0;
    for (; token[index] != '\0'; index++) {
        if (token[index] < '0' || token[index] > '9') {
            return ST_SYNTAX;
        }
        if (parsed > 100000000000000000LL) {
            parsed = 1000000000000000000LL;
        } else {
            parsed = parsed * 10 + (token[index] - '0');
        }
    }
    *value = negative ? -parsed : parsed;
    return ST_OK;
}

StatusCode lex_uid(const char *token) {
    if (token == NULL) {
        return ST_SYNTAX;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 12) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < length; index++) {
        char shape = token[index];
        bool digit = shape >= '0' && shape <= '9';
        bool upper = shape >= 'A' && shape <= 'Z';
        bool lower = shape >= 'a' && shape <= 'z';
        if (!digit && !upper && !lower && shape != '_' && shape != '-') {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

void lex_upper(const char *token, char *output, size_t capacity) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (token[index] != '\0' && index + 1 < capacity) {
        output[index] = (char)toupper((unsigned char)token[index]);
        index++;
    }
    output[index] = '\0';
}

StatusCode lex_choice(const char *token, const char *const *options,
                      int option_count, char *output, size_t capacity) {
    char normalized[16];
    if (token == NULL || capacity == 0) {
        return ST_SYNTAX;
    }
    lex_upper(token, normalized, sizeof(normalized));
    for (int index = 0; index < option_count; index++) {
        if (strcmp(normalized, options[index]) == 0) {
            snprintf(output, capacity, "%s", normalized);
            return ST_OK;
        }
    }
    return ST_DOMAIN;
}
