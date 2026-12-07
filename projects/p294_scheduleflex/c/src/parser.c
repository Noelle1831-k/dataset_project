#include "app.h"

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor) != 0) {
            *cursor = '\0';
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
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            cursor += 1;
        }
    }
    return count;
}

bool valid_id(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > 16) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (letter || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_title(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > 24) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char code = (unsigned char)text[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, long long low, long long high, long long *out) {
    size_t len = strlen(text);
    if (len < 1 || len > 12) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
        if (index >= len) {
            return false;
        }
    }
    long long acc = 0;
    while (index < len) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        index += 1;
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < low || acc > high) {
        return false;
    }
    *out = acc;
    return true;
}
