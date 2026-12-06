#include "app.h"

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long number = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (long long)(ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    *value = number * (long long)sign;
    return true;
}

bool parse_feature(const char *text, int *value) {
    long long number = 0;
    if (!parse_integer(text, &number)) {
        return false;
    }
    if (number < -10000LL || number > 10000LL) {
        return false;
    }
    *value = (int)number;
    return true;
}

int equals_ci(const char *left, const char *right) {
    size_t i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        char a = left[i];
        char b = right[i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a - 'A' + 'a');
        }
        if (b >= 'A' && b <= 'Z') {
            b = (char)(b - 'A' + 'a');
        }
        if (a != b) {
            return 0;
        }
        i += 1;
    }
    return left[i] == '\0' && right[i] == '\0';
}

void split_tokens(char *line, Tokens *tokens) {
    tokens->count = 0;
    char *cursor = line;
    while (*cursor != '\0' && tokens->count < MAX_TOKENS) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens->items[tokens->count] = cursor;
        tokens->count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\n' && *cursor != '\r') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
}
