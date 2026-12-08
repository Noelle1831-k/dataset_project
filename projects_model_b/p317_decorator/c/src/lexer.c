#include "common.h"

static bool lex_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

int lex_split(char *line, char *tokens[], int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (lex_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= cap) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !lex_space(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

StatusCode lex_word(const char *token, int limit, const char **out) {
    if (token == NULL || token[0] == '\0') {
        return ST_BAD_SYNTAX;
    }
    if (!isalpha((unsigned char)token[0])) {
        return ST_BAD_SYNTAX;
    }
    int length = 0;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_') {
            return ST_BAD_SYNTAX;
        }
        length++;
    }
    if (length > limit) {
        return ST_BAD_SYNTAX;
    }
    *out = token;
    return ST_OK;
}

StatusCode lex_command(const char *token, char out[MAX_CMD + 1]) {
    const char *word = NULL;
    StatusCode status = lex_word(token, MAX_CMD, &word);
    if (status != ST_OK) {
        return status;
    }
    int index = 0;
    for (; word[index] != '\0'; index++) {
        out[index] = (char)toupper((unsigned char)word[index]);
    }
    out[index] = '\0';
    return ST_OK;
}

StatusCode lex_int(const char *token, int64_t *out) {
    if (token == NULL || token[0] == '\0') {
        return ST_BAD_SYNTAX;
    }
    const char *cursor = token;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_BAD_SYNTAX;
    }
    int64_t value = 0;
    for (; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_BAD_SYNTAX;
        }
        value = value * 10 + (*cursor - '0');
        if (value > MAX_ABS_INT) {
            return ST_BAD_SYNTAX;
        }
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_int_in(const char *token, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    StatusCode status = lex_int(token, &value);
    if (status != ST_OK) {
        return status;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_expect(int count, int low, int high) {
    if (count < low || count > high) {
        return ST_BAD_SYNTAX;
    }
    return ST_OK;
}
