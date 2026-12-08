#include "common.h"

static bool lex_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

int lex_split(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value) {
    size_t index = 0;
    bool negative = false;
    int64_t parsed = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        int digit;
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        digit = ch - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        parsed = parsed * 10 + digit;
        index++;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return ST_BAD_ARG;
    }
    *value = parsed;
    return ST_OK;
}

bool lex_parse_id(const char *text, char *out) {
    size_t index = 0;
    size_t length = strlen(text);
    if (length == 0 || length > 32 || !lex_alnum(text[0])) {
        return false;
    }
    for (index = 1; index < length; index++) {
        char ch = text[index];
        if (!lex_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    snprintf(out, MAX_ID, "%s", text);
    return true;
}

bool lex_parse_rifle(const char *text, char *out) {
    if (strcmp(text, "M24") != 0 && strcmp(text, "AWM") != 0 &&
        strcmp(text, "BARRETT") != 0) {
        return false;
    }
    snprintf(out, MAX_RIFLE, "%s", text);
    return true;
}
