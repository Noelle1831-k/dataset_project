#include "common.h"

void lex_split(const char *line, LexLine *out) {
    size_t index = 0;
    out->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            ++index;
        }
        if (line[index] == '\0') {
            break;
        }
        const size_t start = index;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            ++index;
        }
        if (out->count < VC_MAX_TOKENS) {
            size_t length = index - start;
            if (length >= VC_TOKEN_MAX) {
                length = VC_TOKEN_MAX - 1;
            }
            memcpy(out->values[out->count], line + start, length);
            out->values[out->count][length] = '\0';
            ++out->count;
        }
    }
}

bool lex_i64(const char *token, int64_t *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    const unsigned long long limit =
        negative ? (unsigned long long)INT64_MAX + 1ULL
                 : (unsigned long long)INT64_MAX;
    unsigned long long value = 0;
    for (; token[index] != '\0'; ++index) {
        const char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        const unsigned long long digit = (unsigned long long)(ch - '0');
        if (value > (limit - digit) / 10ULL) {
            return false;
        }
        value = value * 10ULL + digit;
    }
    if (negative) {
        if (value == (unsigned long long)INT64_MAX + 1ULL) {
            *out = INT64_MIN;
        } else {
            *out = -(int64_t)value;
        }
    } else {
        *out = (int64_t)value;
    }
    return true;
}

bool lex_word(const char *token, char *out) {
    if (token == NULL) {
        return false;
    }
    const size_t length = strlen(token);
    if (length < 1 || length > VC_WORD_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const char ch = token[index];
        const bool accepted =
            (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == '-';
        if (!accepted) {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_sort_key(const char *token) {
    return strcmp(token, "len") == 0 || strcmp(token, "start") == 0 ||
           strcmp(token, "end") == 0 || strcmp(token, "priority") == 0 ||
           strcmp(token, "score") == 0 || strcmp(token, "id") == 0;
}

bool lex_order(const char *token) {
    return strcmp(token, "asc") == 0 || strcmp(token, "desc") == 0;
}

bool lex_limit(const char *token, int *out) {
    int64_t value = 0;
    if (!lex_i64(token, &value) || value < 1 ||
        value > VC_FILTER_LIMIT_MAX) {
        return false;
    }
    *out = (int)value;
    return true;
}
