#include "app.h"
#include <ctype.h>

bool parse_int(const char *text, int low, int high, int *out) {
    int index = 0;
    int value = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '-') {
        return false;
    }
    if (text[0] == '+') {
        index = 1;
        if (text[index] == '\0') {
            return false;
        }
    }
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
    size_t length = strlen(text);
    size_t index = 0;
    if (length == 0 || length > MAX_NAME) {
        return false;
    }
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

int tokenize_line(char *line, char **tokens, int capacity) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (count >= capacity) {
            break;
        }
        tokens[count] = &line[index];
        count += 1;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index < length) {
            line[index] = '\0';
            index += 1;
        }
    }
    return count;
}

bool valid_mode(const char *text) {
    return strcmp(text, "ALL") == 0 || strcmp(text, "PENDING") == 0 ||
           strcmp(text, "SCHEDULED") == 0 || strcmp(text, "DONE") == 0 ||
           strcmp(text, "URGENT") == 0;
}

const char *status_token(int status) {
    if (status == 0) {
        return "PENDING";
    }
    if (status == 1) {
        return "SCHEDULED";
    }
    return "DONE";
}
