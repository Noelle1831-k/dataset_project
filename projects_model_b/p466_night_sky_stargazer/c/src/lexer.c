#include "common.h"

const char *status_code(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "BAD_VALUE";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EXISTS: return "EXISTS";
        case ST_SYNTAX: return "SYNTAX";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
        case ST_CAPACITY: return "CAPACITY";
        case ST_UNKNOWN: return "UNKNOWN_COMMAND";
        default: return "OK";
    }
}

int lex_split(char *line, char **tokens, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (count >= cap) return -1;
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        if (*cursor != '\0') *cursor++ = '\0';
    }
    return count;
}

int lex_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    size_t i;
    char *end = NULL;
    long long parsed;
    if (text[start] == '\0') return 0;
    for (i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') return 0;
    }
    parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || parsed < low || parsed > high) return 0;
    *value = (int64_t)parsed;
    return 1;
}

int lex_identifier(const char *text, char *out, size_t cap) {
    size_t i, length = strlen(text);
    if (length == 0 || length >= cap) return 0;
    for (i = 0; i < length; i++) {
        char ch = text[i];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
            || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) return 0;
    }
    memcpy(out, text, length + 1);
    return 1;
}

int lex_name(const char *text, char *out, size_t cap, bool allow_dash) {
    size_t i, length = strlen(text);
    if (length == 0 || length >= cap) return 0;
    for (i = 0; i < length; i++) {
        char ch = (char)toupper((unsigned char)text[i]);
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')
            || ch == '_' || (allow_dash && ch == '-');
        if (!valid) return 0;
        out[i] = ch;
    }
    out[length] = '\0';
    return 1;
}

bool lex_pair(char *token, char **key, char **value) {
    char *at = strchr(token, '=');
    size_t i;
    if (at == NULL || at == token || at[1] == '\0') return false;
    *at = '\0';
    *key = token;
    *value = at + 1;
    for (i = 0; (*key)[i] != '\0'; i++) {
        (*key)[i] = (char)tolower((unsigned char)(*key)[i]);
    }
    return true;
}
