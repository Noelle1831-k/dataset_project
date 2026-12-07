#include "app.h"

int parse_int(const char *token, int minimum, int maximum, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int sign = 1;
    int index = 0;
    if (token[0] == '+') {
        index = 1;
    } else if (token[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    int value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - 48);
        if (value > 100000000) {
            return 0;
        }
        index += 1;
    }
    value *= sign;
    if (value < minimum || value > maximum) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_color(const char *token, int *out) {
    if (token == NULL || strlen(token) != 7 || token[0] != '#') {
        return 0;
    }
    int value = 0;
    int index = 1;
    while (index < 7) {
        char ch = token[index];
        int digit;
        if (ch >= '0' && ch <= '9') {
            digit = ch - 48;
        } else if (ch >= 'A' && ch <= 'F') {
            digit = ch - 55;
        } else if (ch >= 'a' && ch <= 'f') {
            digit = ch - 87;
        } else {
            return 0;
        }
        value = value * 16 + digit;
        index += 1;
    }
    *out = value;
    return 1;
}

void color_text(int value, char *out) {
    const char *digits = "0123456789ABCDEF";
    out[0] = '#';
    int shift = 20;
    int index = 1;
    while (shift >= 0) {
        out[index] = digits[(value >> shift) & 15];
        index += 1;
        shift -= 4;
    }
    out[7] = '\0';
}

int split_line(char *line, char *parts[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (cursor != NULL && *cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' ||
               *cursor == '\r') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        parts[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\n' && *cursor != '\r') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}
