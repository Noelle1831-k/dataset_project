#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

char *copy_text(const char *text) {
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, length + 1);
    return copy;
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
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
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    if (text[0] == '-') {
        index = 1;
        if (text[1] == '\0') {
            return 0;
        }
    }
    long long acc = 0;
    size_t pos = index;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > 2147483648LL) {
            return 0;
        }
        pos += 1;
    }
    if (index == 1) {
        acc = -acc;
    }
    if (acc < -2147483648LL || acc > 2147483647LL) {
        return 0;
    }
    *value = acc;
    return 1;
}

long long parse_bounded(const char *text, long long low, long long high, const char **error) {
    long long value = 0;
    if (!parse_integer(text, &value)) {
        *error = "ERR PARSE";
        return 0;
    }
    if (value < low || value > high) {
        *error = "ERR RANGE";
        return 0;
    }
    *error = NULL;
    return value;
}

int parse_stars(const char *text, int *value, const char **error) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        *error = "ERR PARSE";
        return 0;
    }
    if (parsed < 1 || parsed > MAX_STARS) {
        *error = "ERR RANGE";
        return 0;
    }
    *error = NULL;
    *value = (int)parsed;
    return 1;
}

int require_arity(char **tokens, int count, int wanted) {
    int index = 0;
    if (count != wanted) {
        return 0;
    }
    while (index < count) {
        if (tokens[index][0] == '\0') {
            return 0;
        }
        index += 1;
    }
    return 1;
}
