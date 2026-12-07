#include "app.h"
#include <ctype.h>

int parser_split(char *line, char *tokens[], int max_tokens) {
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

bool parser_range(const char *text, int low, int high, int *result) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index++;
    }
    value = value * sign;
    if (value < low || value > high) {
        return false;
    }
    *result = (int)value;
    return true;
}

bool parser_valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = 0;
    while (text[length] != '\0') {
        if (isspace((unsigned char)text[length])) {
            return false;
        }
        length++;
    }
    if (length < 1 || length > 32) {
        return false;
    }
    return true;
}
