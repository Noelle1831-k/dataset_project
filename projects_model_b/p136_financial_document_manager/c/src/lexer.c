#include "common.h"

int lex_split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count++] = cursor;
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

bool lex_uint(const char *token, int64_t limit, int64_t *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 14) {
        return false;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
    }
    if (value < 0 || value > limit) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
              ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool lex_category(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9'))) {
            return false;
        }
    }
    return true;
}

bool lex_amount(const char *token, int64_t *out) {
    return lex_uint(token, MAX_AMOUNT, out);
}

bool lex_retention(const char *token, int64_t *out) {
    return lex_uint(token, MAX_RETENTION, out);
}

bool lex_security(const char *token, int64_t *out) {
    int64_t value = 0;
    if (!lex_uint(token, 5, &value) || value < 1) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_steps(const char *token, int64_t *out) {
    int64_t value = 0;
    if (!lex_uint(token, 1000, &value) || value < 1) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_day(const char *token, int64_t *out) {
    return lex_uint(token, MAX_RETENTION, out);
}

bool lex_topk(const char *token, int64_t *out) {
    int64_t value = 0;
    if (!lex_uint(token, 10, &value) || value < 1) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_limit(const char *token, int64_t *out) {
    return lex_uint(token, 100, out);
}
