#include "common.h"

int lex_split(const char *line, char tokens[][MAX_TOKEN], int limit) {
    int count = 0;
    size_t length = 0;
    char current[MAX_TOKEN];
    for (const char *cursor = line; ; ++cursor) {
        char ch = *cursor;
        int separator = ch == '\0' || ch == ' ' || ch == '\t' ||
                        ch == '\r' || ch == '\n';
        if (separator) {
            if (length > 0) {
                if (count >= limit) return -1;
                current[length] = '\0';
                strcpy(tokens[count], current);
                ++count;
                length = 0;
            }
            if (ch == '\0') break;
        } else {
            if (length + 1 >= MAX_TOKEN) return -1;
            current[length++] = ch;
        }
    }
    return count;
}

int lex_identifier(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 32) return 0;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)token[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') return 0;
    }
    return 1;
}

StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    size_t index = text[0] == '+' ? 1 : 0;
    if (text[index] == '\0') return ST_BAD_ARG;
    int64_t value = 0;
    for (; text[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isdigit(ch)) return ST_BAD_ARG;
        int digit = (int)(ch - '0');
        if (value > (high - digit) / 10) return ST_BAD_ARG;
        value = value * 10 + digit;
    }
    if (value < low) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}
