#include "common.h"

void lex_uppercase(char *text)
{
    int index;
    for (index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

int lex_tokenize(char *line, char tokens[][TOKEN_CAP], int max_tokens)
{
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        char *start;
        int length;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        length = (int)(cursor - start);
        if (length >= TOKEN_CAP || count >= max_tokens) {
            return -1;
        }
        memcpy(tokens[count], start, (size_t)length);
        tokens[count][length] = '\0';
        ++count;
    }
    return count;
}

int lex_parse_int(const char *text, i64 low, i64 high, i64 *out)
{
    i64 value = 0;
    const char *cursor = text;
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        value = value * 10 + (i64)(*cursor - '0');
        if (value > high) {
            return 0;
        }
        ++cursor;
    }
    if (value < low) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_parse_id(const char *text, char *out)
{
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length >= ID_CAP) {
        return 0;
    }
    for (index = 0; index < length; ++index) {
        char value = text[index];
        bool alpha = (value >= 'A' && value <= 'Z') ||
                     (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        if (!alpha && !digit && value != '_') {
            return 0;
        }
    }
    for (index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[length] = '\0';
    return 1;
}

int lex_parse_choice(const char *text, const char *const *allowed, int count,
                     char *out)
{
    char value[TOKEN_CAP];
    int index;
    if (strlen(text) >= TOKEN_CAP) {
        return 0;
    }
    strcpy(value, text);
    lex_uppercase(value);
    for (index = 0; index < count; ++index) {
        if (strcmp(value, allowed[index]) == 0) {
            strcpy(out, value);
            return 1;
        }
    }
    return 0;
}
