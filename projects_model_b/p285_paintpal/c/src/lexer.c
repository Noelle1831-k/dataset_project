#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens)
{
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
        tokens[count] = cursor;
        count++;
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

bool lex_is_identifier(const char *text)
{
    size_t length = 0;
    const char *cursor = text;

    if (text == NULL || *text == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (length >= PP_MAX_ID) {
            return false;
        }
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return false;
        }
        length++;
        cursor++;
    }
    return true;
}

int lex_decode_int(const char *text, long long *out)
{
    long long value = 0;
    size_t digits = 0;
    const char *cursor = text;

    if (text == NULL || *text == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9' || digits >= 9) {
            return 0;
        }
        value = value * 10 + (long long)(*cursor - '0');
        digits++;
        cursor++;
    }
    *out = value;
    return 1;
}

int lex_decode_bounded(const char *text, long long low, long long high,
                       long long *out)
{
    long long value = 0;

    if (!lex_decode_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_decode_choice(const char *text, const char *const *choices, int count)
{
    int index = 0;

    if (text == NULL) {
        return -1;
    }
    for (index = 0; index < count; index++) {
        if (strcmp(text, choices[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int lex_split_key_value(char *token, char **key, char **value)
{
    char *separator = NULL;

    if (token == NULL) {
        return 0;
    }
    separator = strchr(token, '=');
    if (separator == NULL) {
        return 0;
    }
    *separator = '\0';
    *key = token;
    *value = separator + 1;
    if (**key == '\0' || **value == '\0') {
        return 0;
    }
    return 1;
}

int lex_equals_ci(const char *left, const char *right)
{
    if (left == NULL || right == NULL) {
        return 0;
    }
    while (*left != '\0' && *right != '\0') {
        if (toupper((unsigned char)*left) != toupper((unsigned char)*right)) {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}
