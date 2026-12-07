#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

void tokenize_line(const char *line, Tokens *tokens) {
    int index = 0;
    int length = 0;
    char current[TOKEN_LEN];
    tokens->count = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (is_space(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (tokens->count < MAX_TOKENS) {
                    memcpy(tokens->items[tokens->count], current, (size_t)length + 1);
                    tokens->count += 1;
                }
                length = 0;
            }
        } else if (length < TOKEN_LEN - 1) {
            current[length] = ch;
            length += 1;
        }
        index += 1;
    }
    if (length > 0 && tokens->count < MAX_TOKENS) {
        current[length] = '\0';
        memcpy(tokens->items[tokens->count], current, (size_t)length + 1);
        tokens->count += 1;
    }
}

bool parse_int(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    size_t length = strlen(text);
    if (start >= length || length - start > 12) {
        return false;
    }
    for (size_t i = start; i < length; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long parsed = 0;
    for (size_t i = start; i < length; ++i) {
        parsed = parsed * 10 + (text[i] - '0');
        if (parsed > 2000000000LL) {
            parsed = 2000000000LL;
        }
    }
    *value = negative ? (int)(-parsed) : (int)parsed;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 31) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}
