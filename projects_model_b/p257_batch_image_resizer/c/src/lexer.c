#include "common.h"

int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < MAX_TOKEN) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    if (count > 0) {
        for (size_t i = 0; tokens[0][i] != '\0'; i++) {
            tokens[0][i] = (char)toupper((unsigned char)tokens[0][i]);
        }
    }
    return count;
}

int lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos++;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    int64_t parsed = 0;
    for (; text[pos] != '\0'; pos++) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) {
            return 0;
        }
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int lex_valid_id(const char *text) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    size_t length = strlen(text);
    if (length > 24) {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int lex_enum(const char *text, const char *const choices[], size_t nchoices,
             char out[], size_t out_size) {
    if (text == NULL || out_size == 0) {
        return 0;
    }
    char upper[MAX_TOKEN];
    size_t length = strlen(text);
    if (length >= sizeof(upper) || length >= out_size) {
        return 0;
    }
    for (size_t i = 0; i <= length; i++) {
        upper[i] = (char)toupper((unsigned char)text[i]);
    }
    for (size_t i = 0; i < nchoices; i++) {
        if (strcmp(upper, choices[i]) == 0) {
            strcpy(out, upper);
            return 1;
        }
    }
    return 0;
}
