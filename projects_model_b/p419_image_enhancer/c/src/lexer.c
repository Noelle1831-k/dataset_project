#include "common.h"

#include <errno.h>

int lex_split(char *line, char *tokens[], int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= cap) {
            return -1;
        }
        tokens[count++] = cursor;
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

bool lex_parse_int(const char *text, int low, int high, int *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    errno = 0;
    char *end = NULL;
    long parsed = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || parsed < low || parsed > high) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool lex_valid_id(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > MAX_ID) {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (!(isalnum((unsigned char)*cursor) || *cursor == '_' || *cursor == '-')) {
            return false;
        }
    }
    return true;
}
