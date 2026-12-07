#include "app.h"

int tokenize(char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        snprintf(tokens[count], TOKEN_LEN, "%s", token);
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

void uppercase_word(char *text) {
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
        index += 1;
    }
}

int parse_integer(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    *out = (int)value;
    return 1;
}

int valid_identifier(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        int word = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!word && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int within(int value, int low, int high) {
    return value >= low && value <= high;
}
