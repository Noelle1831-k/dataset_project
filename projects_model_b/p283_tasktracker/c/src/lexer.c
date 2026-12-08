#include "common.h"

int lex_split(char *line, char *tokens[], size_t max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if ((size_t)count >= max_tokens) {
            return -1;
        }
        tokens[count] = token;
        count++;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

StatusCode lex_parse_uint(const char *text, int64_t low, int64_t high,
                          int64_t *out) {
    int64_t value = 0;
    size_t index;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(ch - '0');
        if (value > high) {
            return ST_BAD_RANGE;
        }
    }
    if (value < low) {
        return ST_BAD_RANGE;
    }
    *out = value;
    return ST_OK;
}

bool lex_parse_pair(char *token, char **key, char **value) {
    char *split = strchr(token, '=');
    if (split == NULL || split == token || split[1] == '\0') {
        return false;
    }
    if (strchr(split + 1, '=') != NULL) {
        return false;
    }
    *split = '\0';
    *key = token;
    *value = split + 1;
    return true;
}

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "SYNTAX";
        case ST_BAD_RANGE: return "RANGE";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_CONFLICT: return "CONFLICT";
        case ST_UNKNOWN: return "UNKNOWN";
    }
    return "UNKNOWN";
}
