#include "app.h"

static bool parser_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int parser_tokenize(char *line, char **tokens, int max_tokens)
{
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && parser_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !parser_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parser_int(const char *token, int low, int high, int *out)
{
    size_t start = 0;
    size_t length = strlen(token);
    int sign = 1;
    long long value = 0;
    if (length == 0) {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= length || length - start > 10) {
        return 0;
    }
    size_t index = start;
    while (index < length) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parser_name(const char *token, int limit)
{
    int length = (int)strlen(token);
    int index = 0;
    if (length == 0 || length > limit) {
        return 0;
    }
    while (index < length) {
        char ch = token[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
