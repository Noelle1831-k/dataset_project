#include "app.h"

#include <ctype.h>

int tokenize_line(char *line, char *tokens[], int max_tokens) {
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

const char *validate_id(const char *token) {
    if (token == NULL) {
        return "ID";
    }
    size_t length = strlen(token);
    if (length == 0 || length >= SID_CAP) {
        return "ID";
    }
    if (!isalpha((unsigned char)token[0])) {
        return "ID";
    }
    for (size_t index = 1; index < length; index++) {
        unsigned char ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return "ID";
        }
    }
    return NULL;
}

const char *parse_int(const char *token, int low, int high, int *value) {
    if (token == NULL || token[0] == '\0') {
        return "RANGE";
    }
    const char *cursor = token;
    int sign = 1;
    if (*cursor == '+' || *cursor == '-') {
        if (*cursor == '-') {
            sign = -1;
        }
        cursor++;
    }
    if (*cursor == '\0') {
        return "RANGE";
    }
    long long number = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return "RANGE";
        }
        number = number * 10 + (*cursor - '0');
        if (number > 1000000000LL) {
            return "RANGE";
        }
        cursor++;
    }
    number *= sign;
    if (number < low || number > high) {
        return "RANGE";
    }
    *value = (int)number;
    return NULL;
}
