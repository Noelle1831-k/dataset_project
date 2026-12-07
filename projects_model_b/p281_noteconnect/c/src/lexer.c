#include "common.h"

StatusCode lex_line(const char *line, Tokens *out) {
    const char *scan = line;
    size_t count = 0;
    out->count = 0;
    out->status = ST_OK;

    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            ++scan;
        }
        if (*scan == '\0') {
            break;
        }
        ++count;
        if (count > NC_MAX_TOKENS) {
            out->status = ST_SYNTAX;
            return out->status;
        }
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            ++scan;
        }
    }
    if (count == 0) {
        out->status = ST_SYNTAX;
        return out->status;
    }

    scan = line;
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            ++scan;
        }
        if (*scan == '\0') {
            break;
        }
        const char *start = scan;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            ++scan;
        }
        size_t length = (size_t)(scan - start);
        if (length == 0 || length > NC_WORD_MAX) {
            out->status = ST_BAD_ARG;
            return out->status;
        }
        memcpy(out->items[out->count], start, length);
        out->items[out->count][length] = '\0';
        ++out->count;
    }
    return ST_OK;
}

bool lex_valid_name(const char *token, size_t limit) {
    size_t length = strlen(token);
    if (length < 1 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)token[index];
        if (ch >= 128) {
            return false;
        }
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_uint(const char *token, int64_t low, int64_t high,
                          int64_t *value) {
    if (*token == '\0') {
        return ST_BAD_ARG;
    }
    int64_t parsed = 0;
    for (const char *scan = token; *scan != '\0'; ++scan) {
        if (!isdigit((unsigned char)*scan)) {
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + (int64_t)(*scan - '0');
        if (parsed > high) {
            return ST_BAD_ARG;
        }
    }
    if (parsed < low) {
        return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}

bool lex_arity(const Tokens *tokens, size_t expected) {
    return tokens->count == expected;
}

bool lex_command_is(const Tokens *tokens, const char *command) {
    if (tokens->count == 0 || strlen(tokens->items[0]) != strlen(command)) {
        return false;
    }
    for (size_t index = 0; command[index] != '\0'; ++index) {
        char left = (char)toupper((unsigned char)tokens->items[0][index]);
        char right = (char)toupper((unsigned char)command[index]);
        if (left != right) {
            return false;
        }
    }
    return true;
}

bool lex_blank(const char *line) {
    for (const char *scan = line; *scan != '\0'; ++scan) {
        if (!isspace((unsigned char)*scan)) {
            return false;
        }
    }
    return true;
}

bool lex_exact_word(const char *line, const char *word) {
    const char *begin = line;
    while (*begin != '\0' && isspace((unsigned char)*begin)) {
        ++begin;
    }
    const char *end = line + strlen(line);
    while (end > begin && isspace((unsigned char)*(end - 1))) {
        --end;
    }
    size_t length = (size_t)(end - begin);
    if (length != strlen(word)) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char left = (char)toupper((unsigned char)begin[index]);
        char right = (char)toupper((unsigned char)word[index]);
        if (left != right) {
            return false;
        }
    }
    return true;
}
