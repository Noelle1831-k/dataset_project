#include "common.h"
int lex_split(char *line, char **tokens, int max_tokens)
{
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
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
int lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out)
{
    int negative = 0;
    int64_t value = 0;
    const char *cursor = text;
    if (text == NULL || *text == '\0') {
        return 0;
    }
    if (*cursor == '-' || *cursor == '+') {
        negative = (*cursor == '-');
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}
int lex_valid_token(const char *text, size_t limit)
{
    size_t length = 0;
    const unsigned char *cursor = (const unsigned char *)text;
    if (text == NULL) {
        return 0;
    }
    while (*cursor != '\0') {
        if (!isalnum(*cursor) && *cursor != '_' && *cursor != '-') {
            return 0;
        }
        length++;
        if (length > limit) {
            return 0;
        }
        cursor++;
    }
    return length > 0;
}
void lex_upper(char *text)
{
    char *cursor = text;
    while (*cursor != '\0') {
        *cursor = (char)toupper((unsigned char)*cursor);
        cursor++;
    }
}
