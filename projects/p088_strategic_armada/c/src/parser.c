#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, Tokens *tokens) {
    tokens->count = 0;
    size_t i = 0;
    size_t length = strlen(line);
    while (i < length) {
        while (i < length && isspace((unsigned char)line[i]) != 0) {
            i += 1;
        }
        if (i >= length) {
            break;
        }
        size_t start = i;
        while (i < length && isspace((unsigned char)line[i]) == 0) {
            i += 1;
        }
        size_t width = i - start;
        if (width > MAX_TOKEN_LEN) {
            return 0;
        }
        if (tokens->count >= MAX_TOKENS) {
            return 0;
        }
        memcpy(tokens->items[tokens->count], line + start, width);
        tokens->items[tokens->count][width] = '\0';
        tokens->count += 1;
    }
    return 1;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > SID_MAX_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool digit = (ch >= '0' && ch <= '9');
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!digit && !alpha) {
            return false;
        }
    }
    return true;
}

bool parse_int_token(const char *text, long long *value) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 9) {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return false;
    }
    long long acc = 0;
    for (; index < length; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
    }
    *value = sign * acc;
    return true;
}

bool parse_bounded(const char *text, long long low, long long high, long long *value) {
    long long parsed = 0;
    if (!parse_int_token(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_sector(const char *text, int *value) {
    if (text != NULL && strcmp(text, "*") == 0) {
        *value = -1;
        return true;
    }
    long long parsed = 0;
    if (!parse_bounded(text, SECTOR_MIN, SECTOR_MAX, &parsed)) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_class(const char *text, char *cls, size_t cap) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 8 || length + 1 > cap) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            cls[i] = (char)(ch - 32);
        } else {
            cls[i] = ch;
        }
    }
    cls[length] = '\0';
    return true;
}
