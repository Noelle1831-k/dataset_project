#include "common.h"

void lex_tokenize(char *line, TokenList *out) {
    out->count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && out->count < TOKEN_CAP) {
        snprintf(out->items[out->count], TOKEN_LEN, "%s", token);
        out->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
}

bool lex_parse_int64(const char *text, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    uint64_t limit = negative ? 2147483648ULL : 2147483647ULL;
    uint64_t magnitude = 0;
    for (; text[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isdigit(ch)) {
            return false;
        }
        uint64_t digit = (uint64_t)(ch - '0');
        if (magnitude > (limit - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    *out = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    return true;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

void lex_upper_copy(const char *text, char *out, size_t cap) {
    size_t index = 0;
    for (; index + 1 < cap && text[index] != '\0'; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[index] = '\0';
}

void lex_lower_copy(const char *text, char *out, size_t cap) {
    size_t index = 0;
    for (; index + 1 < cap && text[index] != '\0'; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[index] = '\0';
}

bool lex_canonical_id(const char *text, char *out, size_t cap) {
    if (!lex_valid_id(text) || cap <= ID_LEN) {
        return false;
    }
    lex_upper_copy(text, out, cap);
    return true;
}

bool lex_valid_title(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > TITLE_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '.' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_split_pair(const char *text, char *key, size_t key_cap,
                    char *value, size_t value_cap) {
    const char *at = strchr(text, '=');
    if (at == NULL || at == text || at[1] == '\0') {
        return false;
    }
    size_t key_len = (size_t)(at - text);
    size_t value_len = strlen(at + 1);
    if (key_len >= key_cap || value_len >= value_cap) {
        return false;
    }
    for (size_t index = 0; index < key_len; ++index) {
        key[index] = (char)tolower((unsigned char)text[index]);
    }
    key[key_len] = '\0';
    memcpy(value, at + 1, value_len + 1);
    return true;
}

bool lex_ieq(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        ++left;
        ++right;
    }
    return *left == '\0' && *right == '\0';
}
