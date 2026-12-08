#include "common.h"

int lex_line(const char *line, TokenList *list) {
    size_t index = 0;
    list->count = 0;
    while (line[index] != '\0' && list->count < MAX_TOKENS) {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            ++index;
        }
        if (line[index] == '\0') break;
        size_t used = 0;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            if (used + 1 < MAX_TOKEN) {
                list->tokens[list->count][used] = line[index];
                ++used;
            }
            ++index;
        }
        list->tokens[list->count][used] = '\0';
        ++list->count;
    }
    return list->count;
}

bool parse_i64(const char *token, int64_t low, int64_t high, int64_t *out) {
    const size_t length = strlen(token);
    if (length == 0 || length > 5) return false;
    size_t index = 0;
    while (index < length) {
        if (token[index] < '0' || token[index] > '9') return false;
        ++index;
    }
    const int64_t value = (int64_t)strtoll(token, NULL, 10);
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool valid_id(const char *token) {
    const size_t length = strlen(token);
    if (length == 0 || length > 20) return false;
    size_t index = 0;
    while (index < length) {
        const char ch = token[index];
        if (!(isalnum((unsigned char)ch) || ch == '_')) return false;
        ++index;
    }
    return true;
}

bool valid_zone(const char *token) {
    const size_t length = strlen(token);
    if (length == 0 || length > 12) return false;
    size_t index = 0;
    while (index < length) {
        const char ch = token[index];
        if (ch < 'A' || ch > 'Z') return false;
        ++index;
    }
    return true;
}
