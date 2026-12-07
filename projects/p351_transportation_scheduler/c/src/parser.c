#include "app.h"

#include <ctype.h>
#include <errno.h>

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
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

bool parse_integer(const char *text, long long *value) {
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
    for (size_t i = start; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_int_token(const char *text, long long low, long long high, int *value) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len < 1 || len > 31) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_mode(const char *text) {
    if (text == NULL) {
        return false;
    }
    return strcmp(text, "WALK") == 0 || strcmp(text, "BUS") == 0 || strcmp(text, "METRO") == 0 ||
           strcmp(text, "CAR") == 0 || strcmp(text, "BIKE") == 0;
}

int mode_rank(const char *mode) {
    if (strcmp(mode, "METRO") == 0) {
        return 0;
    }
    if (strcmp(mode, "BUS") == 0) {
        return 1;
    }
    if (strcmp(mode, "BIKE") == 0) {
        return 2;
    }
    if (strcmp(mode, "CAR") == 0) {
        return 3;
    }
    if (strcmp(mode, "WALK") == 0) {
        return 4;
    }
    return 99;
}
