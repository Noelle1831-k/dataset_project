#include "app.h"

/* Tokenizer and strict canonical integer parsing helpers. */

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int len = 0;
    size_t index = 0;
    char current[TOKEN_LEN];

    while (line[index] != '\0') {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                current[len] = '\0';
                if (count >= max_tokens) {
                    return count;
                }
                strcpy(tokens[count], current);
                count += 1;
                len = 0;
            }
            index += 1;
            continue;
        }
        if (len < TOKEN_LEN - 1) {
            current[len] = ch;
            len += 1;
        }
        index += 1;
    }
    if (len > 0 && count < max_tokens) {
        current[len] = '\0';
        strcpy(tokens[count], current);
        count += 1;
    }
    return count;
}

bool all_digits(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_uint(const char *text, long long limit, long long *out) {
    if (text == NULL || text[0] == '\0' || !all_digits(text)) {
        return false;
    }
    if (text[0] == '0' && text[1] != '\0') {
        return false;
    }
    long long value = 0;
    size_t index = 0;
    while (text[index] != '\0') {
        int digit = (int)(text[index] - '0');
        value = value * 10 + digit;
        if (value > limit) {
            return false;
        }
        index += 1;
    }
    *out = value;
    return true;
}

bool valid_cat(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len < 1 || len > MAX_CAT) {
        return false;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] < 'A' || text[index] > 'Z') {
            return false;
        }
        index += 1;
    }
    return true;
}

const char *num_error(const char *text, long long limit, long long low, long long *out) {
    if (!all_digits(text)) {
        return "SYNTAX";
    }
    long long value = 0;
    if (!parse_uint(text, limit, &value) || value < low) {
        return "ARG";
    }
    *out = value;
    return NULL;
}
