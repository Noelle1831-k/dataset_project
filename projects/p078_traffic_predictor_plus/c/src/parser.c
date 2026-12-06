#include "app.h"

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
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
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t len = strlen(text);
    size_t i = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    } else if (text[0] == '+') {
        i = 1;
    }
    if (i >= len || len - i > 12) {
        return false;
    }
    long long acc = 0;
    while (i < len) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        i += 1;
    }
    *out = negative ? -acc : acc;
    return true;
}

bool parse_bounded(const char *text, int low, int high, int *out) {
    long long parsed = 0;
    if (!parse_int(text, &parsed)) {
        return false;
    }
    if (parsed < (long long)low || parsed > (long long)high) {
        return false;
    }
    *out = (int)parsed;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len < 1 || len > MAX_ID) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool check_arity(int count, int expected) {
    return count == expected;
}
