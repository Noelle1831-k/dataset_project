#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        size_t length = (size_t)(cursor - start);
        if (length > (size_t)TOKEN_LEN) {
            return -1;
        }
        if (count < max_tokens) {
            tokens[count] = start;
            if (*cursor != '\0') {
                *cursor = '\0';
                cursor += 1;
            }
        }
        count += 1;
    }
    return count;
}

bool lex_is_int(const char *token) {
    if (token == NULL || *token == '\0') {
        return false;
    }
    const char *body = token;
    if (*body == '-') {
        body += 1;
    }
    if (*body == '\0') {
        return false;
    }
    size_t length = strlen(body);
    if (length > 19) {
        return false;
    }
    for (const char *scan = body; *scan != '\0'; scan += 1) {
        if (*scan < '0' || *scan > '9') {
            return false;
        }
    }
    if (length > 1 && body[0] == '0') {
        return false;
    }
    return true;
}

bool lex_parse_int(const char *token, int64_t limit, int64_t *value) {
    if (!lex_is_int(token)) {
        return false;
    }
    bool negative = token[0] == '-';
    const char *body = negative ? token + 1 : token;
    int64_t accumulated = 0;
    for (const char *scan = body; *scan != '\0'; scan += 1) {
        accumulated = accumulated * 10 + (int64_t)(*scan - '0');
        if (accumulated > limit) {
            return false;
        }
    }
    *value = negative ? -accumulated : accumulated;
    return true;
}

bool lex_parse_uint(const char *token, int64_t limit, int64_t *value) {
    if (!lex_is_int(token) || token[0] == '-') {
        return false;
    }
    int64_t accumulated = 0;
    for (const char *scan = token; *scan != '\0'; scan += 1) {
        accumulated = accumulated * 10 + (int64_t)(*scan - '0');
        if (accumulated > limit) {
            return false;
        }
    }
    *value = accumulated;
    return true;
}

bool lex_valid_name(const char *token) {
    if (token == NULL || *token == '\0') {
        return false;
    }
    size_t length = strlen(token);
    if (length > 24) {
        return false;
    }
    bool head_letter = (*token >= 'a' && *token <= 'z') || (*token >= 'A' && *token <= 'Z');
    if (!head_letter && *token != '_') {
        return false;
    }
    for (size_t index = 1; index < length; index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_kind(const char *token) {
    return dom_is_kind(token);
}

bool lex_split_pair(const char *token, char *left, size_t left_cap, char *right, size_t right_cap) {
    const char *mark = strchr(token, ':');
    if (mark == NULL || mark == token || *(mark + 1) == '\0') {
        return false;
    }
    if (strchr(mark + 1, ':') != NULL) {
        return false;
    }
    size_t left_len = (size_t)(mark - token);
    size_t right_len = strlen(mark + 1);
    if (left_len + 1 > left_cap || right_len + 1 > right_cap) {
        return false;
    }
    memcpy(left, token, left_len);
    left[left_len] = '\0';
    memcpy(right, mark + 1, right_len);
    right[right_len] = '\0';
    return true;
}
