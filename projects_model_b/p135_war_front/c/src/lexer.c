#include "common.h"

int lex_tokenize(const char *line, TokenList *list) {
    list->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (list->count >= WF_MAX_TOKENS) {
            return -1;
        }
        size_t len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (len + 1 >= WF_MAX_TOKEN) {
                return -1;
            }
            list->items[list->count][len] = *cursor;
            len++;
            cursor++;
        }
        list->items[list->count][len] = '\0';
        list->count++;
    }
    return 0;
}

bool lex_uint(const char *token, int64_t low, int64_t high, int64_t *out,
              const char **err) {
    size_t len = strlen(token);
    if (len == 0 || len > 6) {
        *err = "BAD_NUMBER";
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)token[i])) {
            *err = "BAD_NUMBER";
            return false;
        }
    }
    int64_t value = (int64_t)strtoll(token, NULL, 10);
    if (value < low || value > high) {
        *err = "BAD_NUMBER";
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *token, char *out, size_t cap, const char **err) {
    size_t len = strlen(token);
    if (len == 0 || len > WF_MAX_ID || strcmp(token, "-") == 0 || cap <= len) {
        *err = "BAD_ID";
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = token[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '-') {
            *err = "BAD_ID";
            return false;
        }
    }
    memcpy(out, token, len + 1);
    return true;
}

bool lex_front(const char *token, char *out, size_t cap, const char **err) {
    size_t len = strlen(token);
    if (len == 0 || len > 6 || cap <= len) {
        *err = "BAD_FRONT";
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = token[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit) {
            *err = "BAD_FRONT";
            return false;
        }
    }
    memcpy(out, token, len + 1);
    return true;
}

bool lex_kind(const char *token, char *out, size_t cap, const char **err) {
    if (!dom_valid_kind(token) || cap < strlen(token) + 1) {
        *err = "BAD_KIND";
        return false;
    }
    strcpy(out, token);
    return true;
}
