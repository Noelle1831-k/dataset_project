#include "common.h"

static bool lex_ascii_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

static bool lex_safe_char(char ch) {
    return lex_ascii_alnum(ch) || ch == '_' || ch == '-' || ch == '.';
}

static bool lex_shape(const char *token, size_t limit, bool allow_period) {
    size_t length = strlen(token);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = token[i];
        bool ok = allow_period ? lex_safe_char(ch)
                               : (lex_ascii_alnum(ch) || ch == '_' ||
                                  ch == '-');
        if (!ok) {
            return false;
        }
    }
    return true;
}

StatusCode lex_split(const char *line, LexLine *out) {
    char work[1024];
    size_t length = strlen(line);
    out->count = 0;
    if (length >= sizeof(work)) {
        return ST_BAD_ARG;
    }
    memcpy(work, line, length + 1);
    char *cursor = work;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        size_t token_len = (size_t)(cursor - start);
        if (token_len > MAX_TOKEN_LEN || out->count >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        memcpy(out->tokens[out->count], start, token_len);
        out->tokens[out->count][token_len] = '\0';
        ++out->count;
    }
    return ST_OK;
}

bool lex_parse_i64(const char *token, int64_t limit, int64_t *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = 0; i < length; ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
    }
    if (value > limit) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_id(const char *token) {
    return strcmp(token, "ALL") != 0 &&
           lex_shape(token, MAX_ID_LEN, false);
}

bool lex_valid_category(const char *token) {
    return strcmp(token, "ALL") != 0 &&
           lex_shape(token, MAX_CATEGORY_LEN, false);
}

bool lex_valid_name(const char *token) {
    return lex_shape(token, MAX_NAME_LEN, true);
}

bool lex_upper_command(const char *token) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (token[i] < 'A' || token[i] > 'Z') {
            return false;
        }
    }
    return true;
}
