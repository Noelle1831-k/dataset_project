#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int capacity) {
    int count = 0;
    size_t length = 0;
    const char *cursor = line;
    char current[TOKEN_LEN];
    while (*cursor != '\0') {
        char ch = *cursor;
        int space = (ch == ' ' || ch == '\t' || ch == '\r' ||
                     ch == '\n' || ch == '\f' || ch == '\v');
        if (space) {
            if (length > 0) {
                current[length] = '\0';
                if (count < capacity) {
                    strcpy(tokens[count], current);
                }
                count++;
                length = 0;
            }
        } else if (length < TOKEN_LEN - 1) {
            current[length] = ch;
            length++;
        }
        cursor++;
    }
    if (length > 0) {
        current[length] = '\0';
        if (count < capacity) {
            strcpy(tokens[count], current);
        }
        count++;
    }
    return count > capacity ? capacity : count;
}

int parse_ll(const char *token, long long low, long long high, long long *value) {
    if (token == NULL || token[0] == '\0' || token[0] == '-') {
        return 0;
    }
    if (token[1] != '\0' && token[0] == '0') {
        return 0;
    }
    long long current = 0;
    size_t index = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (current > (high - digit) / 10) {
            return 0;
        }
        current = current * 10 + digit;
        index++;
    }
    if (current < low) {
        return 0;
    }
    *value = current;
    return 1;
}

int valid_category(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > MAX_CATEGORY) {
        return 0;
    }
    size_t index = 0;
    while (token[index] != '\0') {
        unsigned char ch = (unsigned char)token[index];
        if (!(isalnum(ch) || ch == '_')) {
            return 0;
        }
        index++;
    }
    return 1;
}

int valid_kind(const char *token) {
    return strcmp(token, "IN") == 0 || strcmp(token, "EX") == 0;
}
