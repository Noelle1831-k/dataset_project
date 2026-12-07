#include "app.h"

#include <ctype.h>

int split_line(const char *line, char tokens[][TOKEN_MAX], int limit) {
    int count = 0;
    int index = 0;
    int length = 0;
    while (line[index] != '\0') {
        unsigned char ch = (unsigned char)line[index];
        if (isspace(ch)) {
            if (length > 0) {
                if (count >= limit) {
                    break;
                }
                tokens[count][length] = '\0';
                count += 1;
                length = 0;
            }
            index += 1;
            continue;
        }
        if (count < limit && length < TOKEN_MAX - 1) {
            tokens[count][length] = line[index];
            length += 1;
        }
        index += 1;
    }
    if (length > 0 && count < limit) {
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool valid_name(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (alnum || ch == '_') {
            continue;
        }
        return false;
    }
    char first = token[0];
    return (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') ||
           (first >= '0' && first <= '9');
}

bool parse_int(const char *token, long long *out) {
    size_t length = strlen(token);
    if (length == 0 || length > MAX_DIGITS) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        start = 1;
        if (length == 1) {
            return false;
        }
    }
    long long acc = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
    }
    *out = negative ? -acc : acc;
    return true;
}

const char *mode_at(int index) {
    static const char *modes[MODE_COUNT] = {"WALK", "BUS", "TRAIN", "FLY"};
    if (index < 0 || index >= MODE_COUNT) {
        return "";
    }
    return modes[index];
}

bool parse_mode(const char *token) {
    for (int i = 0; i < MODE_COUNT; i += 1) {
        if (strcmp(mode_at(i), token) == 0) {
            return true;
        }
    }
    return false;
}

bool parse_pref(const char *token) {
    return strcmp(token, "FAST") == 0 || strcmp(token, "CHEAP") == 0 ||
           strcmp(token, "BAL") == 0;
}

void copy_text(char *dst, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}
