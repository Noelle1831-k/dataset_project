#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>

int split_words(const char *line, char words[WORD_MAX][TOKEN_MAX]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= WORD_MAX) {
            return -1;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_MAX - 1) {
                return -1;
            }
            words[count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        words[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int_strict(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    char first = text[0];
    if (!(isdigit((unsigned char)first) || first == '+' || first == '-')) {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') {
        return 0;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_ints(char words[WORD_MAX][TOKEN_MAX], int start, int available,
               int expected, int *values) {
    if (available != expected) {
        return 0;
    }
    for (int index = 0; index < expected; ++index) {
        if (!parse_int_strict(words[start + index], &values[index])) {
            return 0;
        }
    }
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int parse_best(char words[WORD_MAX][TOKEN_MAX], int start, int available,
               int *limit) {
    if (available == 0) {
        *limit = 3;
        return 1;
    }
    if (available != 1) {
        return 0;
    }
    int value = 0;
    if (!parse_int_strict(words[start], &value)) {
        return 0;
    }
    if (!in_range(value, 1, 10)) {
        return 0;
    }
    *limit = value;
    return 1;
}
