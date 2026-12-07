#include "app.h"

#include <ctype.h>

int parser_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t length = index - start;
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], line + start, length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parser_parse_bounded(const char *text, int low, int high, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    int parsed = 0;
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return 0;
        }
        parsed = parsed * 10 + (text[index] - '0');
        if (parsed > 1000000) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parser_parse_id(const char *text, char *value) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
        index += 1;
    }
    strcpy(value, text);
    return 1;
}

int parser_parse_kind(const char *text, char *value) {
    if (strcmp(text, "E") != 0 && strcmp(text, "O") != 0 && strcmp(text, "P") != 0) {
        return 0;
    }
    *value = text[0];
    return 1;
}

int parser_parse_coord(const char *text, int *value) {
    return parser_parse_bounded(text, -MAX_COORD, MAX_COORD, value);
}

int parser_parse_step(const char *text, int *value) {
    return parser_parse_bounded(text, -MAX_STEP, MAX_STEP, value);
}
