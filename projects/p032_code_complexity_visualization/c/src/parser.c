#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>

int split_tokens(char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int length = (int)strlen(line);
    int index = 0;
    int count = 0;
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        int start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index > start && count < max_tokens) {
            int width = index - start;
            if (width >= TOKEN_SIZE) {
                width = TOKEN_SIZE - 1;
            }
            memcpy(tokens[count], line + start, (size_t)width);
            tokens[count][width] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return 0;
    }
    *value = parsed;
    return 1;
}

int same_ci(const char *left, const char *right) {
    int index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (toupper((unsigned char)left[index]) != toupper((unsigned char)right[index])) {
            return 0;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

int valid_name(const char *name) {
    size_t length = strlen(name);
    if (length < 1 || length > 32) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char character = (unsigned char)name[index];
        if (!isalnum(character) && character != '_' && character != ':' &&
            character != '.' && character != '/' && character != '-') {
            return 0;
        }
    }
    return 1;
}

int parse_metrics(char tokens[][TOKEN_SIZE], int start, int *loc, int *cc, int *dup) {
    long long a = 0;
    long long b = 0;
    long long c = 0;
    if (!parse_int(tokens[start], &a) || !parse_int(tokens[start + 1], &b) ||
        !parse_int(tokens[start + 2], &c)) {
        return 0;
    }
    if (a < 1 || a > 1000000 || b < 1 || b > 1000000 || c < 0 || c > 10000) {
        return -1;
    }
    *loc = (int)a;
    *cc = (int)b;
    *dup = (int)c;
    return 1;
}
