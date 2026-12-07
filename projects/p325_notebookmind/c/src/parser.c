#include "app.h"

#include <ctype.h>

int split_line(char *line, char *command, char *tokens[], int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    command[0] = '\0';
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length > 31) {
        length = 31;
    }
    for (size_t i = 0; i < length; i += 1) {
        command[i] = (char)toupper((unsigned char)token[i]);
    }
    command[length] = '\0';
    while (count < capacity) {
        token = strtok(NULL, " \t\r\n");
        if (token == NULL) {
            break;
        }
        tokens[count] = token;
        count += 1;
    }
    return count;
}

int parse_int(const char *text, int low, int high) {
    if (text == NULL || text[0] == '\0') {
        return -1;
    }
    size_t pos = 0;
    if (text[0] == '+') {
        pos = 1;
    } else if (text[0] == '-') {
        return -1;
    }
    size_t length = strlen(text);
    if (pos >= length || length - pos > 6) {
        return -1;
    }
    long total = 0;
    for (size_t i = pos; i < length; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
        total = total * 10 + (text[i] - '0');
    }
    if (total < low || total > high) {
        return -1;
    }
    return (int)total;
}

bool is_token(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_kind(const char *text) {
    return strcmp(text, "idea") == 0 || strcmp(text, "map") == 0
        || strcmp(text, "flow") == 0 || strcmp(text, "diagram") == 0;
}

bool validate_idea(const char *page, const char *kind, const char *color,
                   const char *label, const char *weight) {
    if (parse_int(page, 1, 999) < 0) {
        return false;
    }
    if (!valid_kind(kind) || !is_token(color) || !is_token(label)) {
        return false;
    }
    return parse_int(weight, 1, 100) >= 0;
}

bool validate_field(const char *field, const char *value) {
    if (strcmp(field, "page") == 0) {
        return parse_int(value, 1, 999) >= 0;
    }
    if (strcmp(field, "kind") == 0) {
        return valid_kind(value);
    }
    if (strcmp(field, "color") == 0 || strcmp(field, "label") == 0) {
        return is_token(value);
    }
    if (strcmp(field, "weight") == 0) {
        return parse_int(value, 1, 100) >= 0;
    }
    return false;
}
