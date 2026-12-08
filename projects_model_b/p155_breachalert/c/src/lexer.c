#include "common.h"

static void lex_copy(char *target, size_t capacity, const char *source,
                     size_t length) {
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

int lex_split(const char *line, char tokens[][MAX_TOKEN], int limit) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (count < limit) {
            lex_copy(tokens[count], MAX_TOKEN, start, (size_t)(cursor - start));
        }
        count++;
    }
    return count > limit ? limit : count;
}

long long lex_parse_int(const char *text, int *ok) {
    *ok = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int index = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        long long digit = text[index] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        index++;
    }
    *ok = 1;
    return sign * value;
}

bool lex_is_alnum(const char *text, size_t maximum) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > maximum) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i])) {
            return false;
        }
    }
    return true;
}

bool lex_parse_assignment(const char *token, char *key, char *value) {
    const char *marker = strchr(token, '=');
    if (marker == NULL || marker == token || marker[1] == '\0') {
        return false;
    }
    lex_copy(key, MAX_TOKEN, token, (size_t)(marker - token));
    lex_copy(value, MAX_TOKEN, marker + 1, strlen(marker + 1));
    return true;
}

bool lex_parse_filter(const char *token, char *key, char *op, char *value) {
    const char *operators[] = {">=", "<=", ">", "<", "="};
    for (int i = 0; i < 5; i++) {
        const char *marker = strstr(token, operators[i]);
        if (marker != NULL && marker != token) {
            const char *start = marker + strlen(operators[i]);
            if (*start == '\0') {
                continue;
            }
            lex_copy(key, MAX_TOKEN, token, (size_t)(marker - token));
            lex_copy(op, 4, operators[i], strlen(operators[i]));
            lex_copy(value, MAX_TOKEN, start, strlen(start));
            return true;
        }
    }
    return false;
}
