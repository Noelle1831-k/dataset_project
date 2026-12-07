#include "app.h"

int tokenize_line(char *line, char **tokens, int maximum) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= maximum) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    char *end = NULL;
    errno = 0;
    long long number = strtoll(token, &end, 10);
    if (errno != 0 || end == token || *end != '\0') {
        return false;
    }
    *value = number;
    return true;
}

bool parse_args(char **tokens, int count, int start, int amount, long long *out) {
    if (count != start + amount) {
        return false;
    }
    for (int index = 0; index < amount; index += 1) {
        if (!parse_int(tokens[start + index], &out[index])) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *value) {
    if (value == NULL || value[0] == '\0' || strlen(value) > MAX_ID_LEN) {
        return false;
    }
    if (strcmp(value, "ALL") == 0) {
        return false;
    }
    for (size_t index = 0; value[index] != '\0'; index += 1) {
        char ch = value[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
