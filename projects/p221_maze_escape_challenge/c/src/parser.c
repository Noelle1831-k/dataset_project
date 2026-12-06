#include "app.h"

#include <ctype.h>
#include <limits.h>

static int known_command(const char *name) {
    static const char *commands[] = {"INIT", "MOVE", "UNDO", "STATE",
                                     "MAP", "RANK", "STATS", "QUIT"};
    int index = 0;
    while (index < LEVEL_COUNT + 3) {
        if (strcmp(name, commands[index]) == 0) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

static int expected_arity(const char *name) {
    if (strcmp(name, "INIT") == 0 || strcmp(name, "MOVE") == 0 ||
        strcmp(name, "RANK") == 0) {
        return 1;
    }
    if (strcmp(name, "MAP") == 0) {
        return 4;
    }
    return 0;
}

int split_line(char *line, char tokens[][TOKEN_LEN], int capacity) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (count < capacity) {
            size_t length = index - start;
            if (length >= TOKEN_LEN) {
                length = TOKEN_LEN - 1;
            }
            memcpy(tokens[count], line + start, length);
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_integer(const char *token, long long *value) {
    if (token[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        parsed = parsed * 10 + digit;
        index += 1;
    }
    *value = sign * parsed;
    return 1;
}

int parse_command(char tokens[][TOKEN_LEN], int count, char *name, char *error) {
    size_t index = 0;
    while (tokens[0][index] != '\0' && index < TOKEN_LEN - 1) {
        name[index] = (char)toupper((unsigned char)tokens[0][index]);
        index += 1;
    }
    name[index] = '\0';
    error[0] = '\0';
    if (!known_command(name)) {
        strcpy(error, "CMD");
        return 1;
    }
    if (count - 1 != expected_arity(name)) {
        strcpy(error, "SYNTAX");
        return 1;
    }
    return 1;
}

int parse_level(const char *token, int *level) {
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return 0;
    }
    if (value < 1 || value > LEVEL_COUNT) {
        return 0;
    }
    *level = (int)value;
    return 1;
}

int parse_direction(const char *token, char *direction) {
    size_t index = 0;
    while (token[index] != '\0' && index < TOKEN_LEN - 1) {
        direction[index] = (char)toupper((unsigned char)token[index]);
        index += 1;
    }
    direction[index] = '\0';
    if (strcmp(direction, "N") == 0 || strcmp(direction, "S") == 0 ||
        strcmp(direction, "E") == 0 || strcmp(direction, "W") == 0) {
        return 1;
    }
    return 0;
}

int parse_positive(const char *token, int maximum, int *value) {
    long long parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return 0;
    }
    if (parsed < 1 || parsed > maximum) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}
