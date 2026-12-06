#include "app.h"

static bool space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && space_char(*cursor)) {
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
        while (*cursor != '\0' && !space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long)(ch - '0');
        if (value > 2000000000L) {
            return false;
        }
        index += 1;
    }
    *out = (int)(sign * value);
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_word(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        if (text[i] < '!' || text[i] > '~') {
            return false;
        }
    }
    return true;
}

bool int_in(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
