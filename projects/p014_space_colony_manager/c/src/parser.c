#include "app.h"

#include <ctype.h>
#include <errno.h>

int split_words(const char *line, char words[][TOKEN_LEN], int max_words) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (start < index && count < max_words) {
            size_t length = index - start;
            if (length >= TOKEN_LEN) {
                length = TOKEN_LEN - 1;
            }
            memcpy(words[count], line + start, length);
            words[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

void uppercase_copy(const char *source, char *target, size_t cap) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

int parse_integer(const char *token, long long low, long long high, long long *out) {
    int index = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[index] == '+' || token[index] == '-') {
        index += 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    while (token[index] != '\0') {
        if (!isdigit((unsigned char)token[index])) {
            return 0;
        }
        index += 1;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_planet(const char *token, char *out) {
    uppercase_copy(token, out, 16);
    if (strcmp(out, "MARS") == 0 || strcmp(out, "EUROPA") == 0
        || strcmp(out, "TITAN") == 0) {
        return 1;
    }
    return 0;
}

int type_from_name(const char *token) {
    char name[TOKEN_LEN];
    uppercase_copy(token, name, TOKEN_LEN);
    if (strcmp(name, "HAB") == 0) {
        return KIND_HAB;
    }
    if (strcmp(name, "LAB") == 0) {
        return KIND_LAB;
    }
    if (strcmp(name, "MINE") == 0) {
        return KIND_MINE;
    }
    if (strcmp(name, "REACTOR") == 0) {
        return KIND_REACTOR;
    }
    if (strcmp(name, "FARM") == 0) {
        return KIND_FARM;
    }
    return -1;
}

const char *type_name(int kind) {
    static const char *names[5] = {"HAB", "LAB", "MINE", "REACTOR", "FARM"};
    if (kind < 0 || kind > 4) {
        return "?";
    }
    return names[kind];
}

int require_args(int count, int expected) {
    return count == expected;
}
