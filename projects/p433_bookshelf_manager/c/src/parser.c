#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_words(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (is_space(*cursor)) {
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
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_uint(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int value = 0;
    size_t index = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
        index += 1;
    }
    if (value < low) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool join_from(char **tokens, int start, int count, char *out, int cap) {
    int length = 0;
    out[0] = '\0';
    for (int index = start; index < count; index += 1) {
        if (index > start) {
            if (length + 1 >= cap) {
                return false;
            }
            out[length] = ' ';
            length += 1;
        }
        const char *word = tokens[index];
        for (size_t pos = 0; word[pos] != '\0'; pos += 1) {
            if (length + 1 >= cap) {
                return false;
            }
            out[length] = word[pos];
            length += 1;
        }
    }
    out[length] = '\0';
    return length > 0;
}
