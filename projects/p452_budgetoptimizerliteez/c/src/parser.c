#include "app.h"

int tokenize_line(const char *line, char tokens[][MAX_TOKEN]) {
    int count = 0;
    size_t cursor = 0;
    while (line[cursor] != '\0') {
        while (line[cursor] != '\0' && isspace((unsigned char)line[cursor])) {
            cursor += 1;
        }
        if (line[cursor] == '\0') {
            break;
        }
        size_t start = cursor;
        while (line[cursor] != '\0' && !isspace((unsigned char)line[cursor])) {
            cursor += 1;
        }
        size_t length = cursor - start;
        if (length >= MAX_TOKEN || count >= MAX_TOKENS) {
            return -1;
        }
        memcpy(tokens[count], line + start, length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

long long parse_integer(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 18) {
        return -1;
    }
    size_t i;
    for (i = 0; i < length; i += 1) {
        if (!isdigit((unsigned char)text[i])) {
            return -1;
        }
    }
    long long value = 0;
    for (i = 0; i < length; i += 1) {
        value = value * 10 + (long long)(text[i] - '0');
    }
    if (value > MAX_PARSE) {
        return -1;
    }
    return value;
}

char parse_kind(const char *text) {
    if (strcmp(text, "I") == 0) {
        return 'I';
    }
    if (strcmp(text, "E") == 0) {
        return 'E';
    }
    return '\0';
}

int valid_cat(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 15) {
        return 0;
    }
    if (strcmp(text, "ALL") == 0) {
        return 0;
    }
    size_t i;
    for (i = 0; i < length; i += 1) {
        char ch = text[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_id(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}

int valid_amount(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}

int valid_day(long long value) {
    return value >= 1 && value <= 366;
}

int valid_limit(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}
