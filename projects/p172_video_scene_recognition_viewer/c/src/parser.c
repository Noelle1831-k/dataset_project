#include "app.h"

#include <ctype.h>

int tokenize_line(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < capacity) {
            tokens[count] = cursor;
            count += 1;
        }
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

bool is_ident(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 12) {
        return false;
    }
    char first = text[0];
    bool first_ok = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
    if (!first_ok) {
        return false;
    }
    for (size_t i = 1; i < len; ++i) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_title(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 20) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, long long low, long long high, long long *value) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 12) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == len) {
        return false;
    }
    for (size_t i = start; i < len; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool equals_ci(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return false;
    }
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
        a += 1;
        b += 1;
    }
    return *a == '\0' && *b == '\0';
}

void emit_error(const char *code) {
    printf("ERR %s\n", code);
}
