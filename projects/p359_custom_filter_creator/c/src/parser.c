#include "app.h"

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *pos = line;
    while (*pos != '\0') {
        while (*pos == ' ' || *pos == '\t' || *pos == '\r' || *pos == '\n') {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = pos;
        count += 1;
        while (*pos != '\0' && *pos != ' ' && *pos != '\t' && *pos != '\r' &&
               *pos != '\n') {
            pos += 1;
        }
        if (*pos != '\0') {
            *pos = '\0';
            pos += 1;
        }
    }
    return count;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_int(const char *text, long long *out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
        index += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int is_quit(char **tokens, int count) {
    return count == 1 && strcmp(tokens[0], "QUIT") == 0;
}
