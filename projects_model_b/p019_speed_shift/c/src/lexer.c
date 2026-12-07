#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens)
{
    int count = 0;
    char *cursor = line;

    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
    }
    return count;
}

int lex_valid_id(const char *text)
{
    size_t length;
    size_t index;
    int ok = 1;

    if (text == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length < 1 || length > (size_t)ID_MAX) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!letter && !digit && ch != '_' && ch != '-') {
            ok = 0;
            break;
        }
    }
    return ok;
}

int lex_decode_int(const char *text, int64_t *out)
{
    size_t index = 0;
    int negative = 0;
    int64_t value = 0;

    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = (text[0] == '-');
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    for (; text[index] != '\0'; index++) {
        int digit;
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return 1;
}

int lex_decode_bounded(const char *text, int64_t lo, int64_t hi, int64_t *out)
{
    int64_t value = 0;

    if (!lex_decode_int(text, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_split_csv(char *text, char **items, int max_items)
{
    int count = 0;
    char *cursor = text;

    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    items[count] = cursor;
    count++;
    while (*cursor != '\0') {
        if (*cursor == ',') {
            if (count >= max_items) {
                return 0;
            }
            *cursor = '\0';
            cursor++;
            if (*cursor == '\0' || *cursor == ',') {
                return 0;
            }
            items[count] = cursor;
            count++;
        } else {
            cursor++;
        }
    }
    return count;
}
