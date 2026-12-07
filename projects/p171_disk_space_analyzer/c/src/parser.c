#include "app.h"

#include <ctype.h>

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int length = 0;
    bool in_token = false;
    char current[TOKEN_MAX];
    size_t i = 0;
    while (line[i] != '\0') {
        unsigned char ch = (unsigned char)line[i];
        if (isspace(ch)) {
            if (in_token) {
                current[length] = '\0';
                if (count < max_tokens) {
                    strcpy(tokens[count], current);
                    count += 1;
                }
                length = 0;
                in_token = false;
            }
        } else {
            if (length < TOKEN_MAX - 1) {
                current[length] = (char)ch;
                length += 1;
            }
            in_token = true;
        }
        i += 1;
    }
    if (in_token) {
        current[length] = '\0';
        if (count < max_tokens) {
            strcpy(tokens[count], current);
            count += 1;
        }
    }
    return count;
}

bool valid_label(const char *text, size_t limit) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t length = strlen(text);
    if (length > limit) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '.' && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_uint(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t length = strlen(token);
    if (length > 12) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < length; ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (value > MAX_SIZE) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_count(const char *token, long long limit, int *out) {
    long long value = 0;
    if (!parse_uint(token, &value)) {
        return false;
    }
    if (value < 1 || value > limit) {
        return false;
    }
    *out = (int)value;
    return true;
}

int classify(const char *line, char *verb, char args[][TOKEN_MAX], int *argc) {
    char tokens[TOKEN_MAX_COUNT][TOKEN_MAX];
    int count = tokenize(line, tokens, TOKEN_MAX_COUNT);
    verb[0] = '\0';
    *argc = 0;
    if (count == 0) {
        return 0;
    }
    strcpy(verb, tokens[0]);
    for (int i = 1; i < count; ++i) {
        strcpy(args[i - 1], tokens[i]);
    }
    *argc = count - 1;
    return count;
}
