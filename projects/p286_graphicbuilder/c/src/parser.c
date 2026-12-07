#include "app.h"
#include <errno.h>

static bool is_space(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n';
}

bool parse_integer(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    for (size_t index = start; text[index] != '\0'; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    *out = value;
    return true;
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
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

void uppercase(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
    }
}

bool parse_args(char **args, int count, long long values[], int expected) {
    if (count != expected) {
        return false;
    }
    for (int index = 0; index < count; index += 1) {
        if (!parse_integer(args[index], &values[index])) {
            return false;
        }
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
