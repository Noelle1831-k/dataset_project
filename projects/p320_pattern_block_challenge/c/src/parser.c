#include "app.h"

#include <ctype.h>

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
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

bool parse_int_token(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long number = 0;
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        number = number * 10 + (token[index] - '0');
        if (number > (long long)INT_LIMIT + 1) {
            return false;
        }
        index++;
    }
    if (negative) {
        number = -number;
    }
    if (number < -INT_LIMIT || number > INT_LIMIT) {
        return false;
    }
    *value = (int)number;
    return true;
}

bool valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 32) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = token[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_shape(const char *token) {
    if (token == NULL) {
        return false;
    }
    return strcmp(token, "SQ") == 0 || strcmp(token, "LN") == 0 ||
           strcmp(token, "L") == 0 || strcmp(token, "T") == 0 ||
           strcmp(token, "Z") == 0;
}
