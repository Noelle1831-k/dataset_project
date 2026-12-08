#include "common.h"

static const char *skip_space(const char *cursor) {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
    return cursor;
}

static int read_token(const char **cursor, char *out, size_t capacity) {
    const char *start = skip_space(*cursor);
    size_t length = 0;
    while (start[length] != '\0' && !isspace((unsigned char)start[length])) ++length;
    if (length >= capacity) return -1;
    memcpy(out, start, length);
    out[length] = '\0';
    *cursor = start + length;
    return (int)length;
}

StatusCode lex_line(const char *raw, Line *line) {
    const char *cursor = raw;
    int length = read_token(&cursor, line->verb, sizeof(line->verb));
    if (length < 0) return ST_BAD_ARG;
    if (length == 0) return ST_EMPTY;
    for (int index = 0; index < length; ++index) {
        line->verb[index] = (char)toupper((unsigned char)line->verb[index]);
    }
    line->argc = 0;
    for (;;) {
        const char *probe = skip_space(cursor);
        if (*probe == '\0') break;
        if (line->argc >= TW_MAX_ARGS) return ST_SYNTAX;
        if (read_token(&cursor, line->args[line->argc], TW_TOKEN) < 0) return ST_BAD_ARG;
        ++line->argc;
    }
    return ST_OK;
}

StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *value) {
    size_t length = strlen(token);
    size_t start = token[0] == '-' ? 1u : 0u;
    if (start == length) return ST_BAD_ARG;
    int64_t decoded = 0;
    for (size_t index = start; index < length; ++index) {
        if (!isdigit((unsigned char)token[index])) return ST_BAD_ARG;
        decoded = decoded * 10 + (token[index] - '0');
        if (decoded > 1000000) return ST_BAD_ARG;
    }
    if (start == 1u) decoded = -decoded;
    if (decoded < low || decoded > high) return ST_BAD_ARG;
    *value = decoded;
    return ST_OK;
}

StatusCode lex_name(const char *token, size_t limit) {
    size_t length = strlen(token);
    if (length == 0 || length > limit) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_status(const char *token, bool allow_all, char *out) {
    size_t length = strlen(token);
    if (length == 0 || length >= TW_TOKEN) return ST_BAD_ARG;
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)token[index]);
    }
    out[length] = '\0';
    bool valid = strcmp(out, "OPEN") == 0 || strcmp(out, "ACTIVE") == 0 ||
                 strcmp(out, "DONE") == 0;
    if (allow_all && strcmp(out, "ALL") == 0) valid = true;
    return valid ? ST_OK : ST_BAD_ARG;
}

bool lex_arity(const Line *line, int expected) {
    return line->argc == expected;
}
