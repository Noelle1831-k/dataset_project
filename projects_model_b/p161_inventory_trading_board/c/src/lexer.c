#include "common.h"

int lex_tokenize(char *line, char tokens[][P161_TOKEN_MAX], int max_tokens) {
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
            break;
        }
        int len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (len < P161_TOKEN_MAX - 1) {
                tokens[count][len] = *cursor;
                len++;
            }
            cursor++;
        }
        tokens[count][len] = '\0';
        count++;
    }
    return count;
}

bool lex_valid_id(const char *tok) {
    // Identifiers are short ASCII words shared verbatim by every port.
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 15) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_decode_uint(const char *tok, int64_t low, int64_t high,
                           int64_t *out) {
    // Strict base-10 decode with an explicit inclusive bound.
    if (tok == NULL || out == NULL) {
        return ST_BAD_ARG;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 12) {
        return ST_BAD_ARG;
    }
    int64_t total = 0;
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        total = total * 10 + (int64_t)(ch - '0');
        if (total > high) {
            return ST_BAD_ARG;
        }
    }
    if (total < low) {
        return ST_BAD_ARG;
    }
    *out = total;
    return ST_OK;
}

void lex_upper(const char *tok, char *out, size_t cap) {
    // ASCII-only command normalisation keeps parity with all other ports.
    if (tok == NULL || out == NULL || cap == 0) {
        return;
    }
    size_t i = 0;
    for (; tok[i] != '\0' && i + 1 < cap; i++) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 32);
        } else {
            out[i] = ch;
        }
    }
    out[i] = '\0';
}
