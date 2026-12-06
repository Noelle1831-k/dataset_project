#include "app.h"

long long parse_int(const char *text, int *ok) {
    *ok = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[start] == '\0') {
        return 0;
    }
    for (size_t i = start; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (end == NULL || end[0] != '\0') {
        return 0;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return 0;
    }
    *ok = 1;
    return value;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 20) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char c = text[i];
        int digit = c >= '0' && c <= '9';
        int upper = c >= 'A' && c <= 'Z';
        int lower = c >= 'a' && c <= 'z';
        if (!(digit || upper || lower || c == '_')) {
            return 0;
        }
    }
    return 1;
}

void tokenize(const char *line, TokenList *tokens) {
    tokens->count = 0;
    snprintf(tokens->text, sizeof(tokens->text), "%s", line);
    char *cursor = tokens->text;
    while (*cursor != '\0' && tokens->count < MAX_TOKENS) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens->items[tokens->count] = cursor;
        tokens->count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
}

int parse_bounds(const TokenList *tokens, int index, long long *low, long long *high) {
    if (tokens->count != index + 2) {
        return 0;
    }
    int ok_low = 0;
    int ok_high = 0;
    long long first = parse_int(tokens->items[index], &ok_low);
    long long second = parse_int(tokens->items[index + 1], &ok_high);
    if (!ok_low || !ok_high) {
        return 0;
    }
    if (first < 0 || second > 1000000000LL || first > second) {
        return 0;
    }
    *low = first;
    *high = second;
    return 1;
}
