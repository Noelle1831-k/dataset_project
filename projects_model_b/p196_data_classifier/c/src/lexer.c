#include "common.h"

size_t lex_tokenize(const char *line, Token *tokens, size_t max_tokens) {
    size_t count = 0;
    const char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t used = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (used + 1 < TOKEN_MAX) {
                tokens[count].text[used++] = *cursor;
            }
            cursor++;
        }
        tokens[count].text[used] = '\0';
        count++;
    }
    return count;
}

bool lex_identifier(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool lex_label(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > LABEL_MAX) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

Decoded lex_int(const char *token, int64_t low, int64_t high) {
    Decoded out;
    out.value = 0;
    out.error = NULL;
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (token[pos] == '\0') {
        out.error = "TYPE";
        return out;
    }
    int64_t limit = llabs(low) > llabs(high) ? llabs(low) : llabs(high);
    int64_t value = 0;
    bool huge = false;
    for (; token[pos] != '\0'; pos++) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            out.error = "TYPE";
            return out;
        }
        if (!huge) {
            if (value > (limit - (ch - '0')) / 10) {
                huge = true;
            } else {
                value = value * 10 + (ch - '0');
            }
        }
    }
    if (huge) {
        out.error = "RANGE";
        return out;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        out.error = "RANGE";
        return out;
    }
    out.value = value;
    return out;
}

Decoded lex_coord(const char *token) {
    return lex_int(token, COORD_MIN, COORD_MAX);
}
