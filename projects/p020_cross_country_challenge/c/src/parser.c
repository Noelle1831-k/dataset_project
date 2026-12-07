#include "app.h"

#include <ctype.h>

bool tokenize_line(const char *line, char tokens[][MAX_TOKEN], int *count) {
    int length = (int)strlen(line);
    int index = 0;
    int found = 0;
    if (length > MAX_LINE) {
        return false;
    }
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (found >= MAX_TOKENS) {
            return false;
        }
        int start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        int token_len = index - start;
        if (token_len >= MAX_TOKEN) {
            return false;
        }
        memcpy(tokens[found], line + start, (size_t)token_len);
        tokens[found][token_len] = '\0';
        found += 1;
    }
    *count = found;
    return true;
}

bool parse_int(const char *token, long long *value) {
    int length = (int)strlen(token);
    int index = 0;
    bool negative = false;
    if (length == 0) {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index == length) {
        return false;
    }
    long long parsed = 0;
    while (index < length) {
        char character = token[index];
        if (character < '0' || character > '9') {
            return false;
        }
        parsed = parsed * 10 + (character - '0');
        if (parsed > 9000000000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool valid_id(const char *token) {
    int length = (int)strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        char character = token[index];
        bool letter = (character >= 'A' && character <= 'Z') ||
                      (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_') {
            return false;
        }
    }
    return true;
}

int terrain_code(int progress) {
    int segment = progress / 100;
    return segment % 4;
}

int terrain_bp(int progress) {
    static const int values[4] = {10000, 7000, 5500, 8000};
    return values[terrain_code(progress)];
}
